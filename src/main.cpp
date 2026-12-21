/*
 * PHYSICA — Physics Laboratory
 * Copyright (C) 2026 Saket Gangulakunti
 * Licensed under the GNU General Public License v3.0 only (GPL-3.0-only).
 * See the LICENSE file for details.
 */

#include <SDL.h>
#include <SDL_ttf.h>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <chrono>
#include <algorithm>

#include "physica/world.h"

using namespace physica;

static const int WINDOW_W = 1280;
static const int WINDOW_H = 720;
static const char* APP_TITLE = "PHYSICA — Scientific Physics Laboratory  v0.1.1";

struct AppState {
    World world;
    bool running = true;
    bool paused = false;
    int selected_exp = 0;
    std::vector<std::string> experiments;
    bool show_trails = true;
    bool show_velocity = true;
    bool show_energy = true;
    float fps = 0.0f;
    int frame_count = 0;
    std::chrono::steady_clock::time_point last_fps_time;
    std::vector<std::vector<Vec2>> trails;
    EnergyStats energy;
};

static void draw_filled_circle(SDL_Renderer* ren, int cx, int cy, int r,
                              Uint8 cr, Uint8 cg, Uint8 cb, Uint8 ca = 255) {
    SDL_SetRenderDrawColor(ren, cr, cg, cb, ca);
    for (int dy = -r; dy <= r; ++dy) {
        int dx = static_cast<int>(std::sqrt(std::max(0, r * r - dy * dy)));
        SDL_RenderDrawLine(ren, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

static void draw_text(SDL_Renderer* ren, TTF_Font* font, const std::string& text,
                      int x, int y, Uint8 r = 220, Uint8 g = 230, Uint8 b = 255) {
    if (!font || text.empty()) return;
    SDL_Color color = {r, g, b, 255};
    SDL_Surface* surf = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if (!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
    if (tex) {
        SDL_Rect dst = {x, y, surf->w, surf->h};
        SDL_RenderCopy(ren, tex, nullptr, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}

static void render(SDL_Renderer* ren, AppState& state, TTF_Font* font, TTF_Font* font_sm) {
    // Background
    SDL_SetRenderDrawColor(ren, 8, 12, 20, 255);
    SDL_RenderClear(ren);

    // Subtle grid
    SDL_SetRenderDrawColor(ren, 18, 26, 40, 255);
    for (int x = 0; x < WINDOW_W; x += 40)
        SDL_RenderDrawLine(ren, x, 0, x, WINDOW_H);
    for (int y = 0; y < WINDOW_H; y += 40)
        SDL_RenderDrawLine(ren, 0, y, WINDOW_W, y);

    // Trails
    if (state.show_trails) {
        for (const auto& trail : state.trails) {
            if (trail.size() < 2) continue;
            SDL_SetRenderDrawColor(ren, 0, 160, 200, 70);
            for (size_t t = 1; t < trail.size(); ++t) {
                SDL_RenderDrawLine(ren,
                    static_cast<int>(trail[t-1].x), static_cast<int>(trail[t-1].y),
                    static_cast<int>(trail[t].x), static_cast<int>(trail[t].y));
            }
        }
    }

    // Springs
    SDL_SetRenderDrawColor(ren, 80, 190, 255, 200);
    for (const auto& s : state.world.springs()) {
        if (!s.active || !s.a || !s.b) continue;
        SDL_RenderDrawLine(ren,
            static_cast<int>(s.a->position.x), static_cast<int>(s.a->position.y),
            static_cast<int>(s.b->position.x), static_cast<int>(s.b->position.y));
    }

    // Bodies
    for (const auto& bptr : state.world.bodies()) {
        Body* b = bptr.get();
        if (!b->is_active) continue;

        if (b->shape == ShapeType::Circle) {
            draw_filled_circle(ren,
                static_cast<int>(b->position.x), static_cast<int>(b->position.y),
                static_cast<int>(b->radius), b->r, b->g, b->b, b->a);
        } else {
            SDL_Rect rect = {
                static_cast<int>(b->position.x - b->half_w),
                static_cast<int>(b->position.y - b->half_h),
                static_cast<int>(b->half_w * 2),
                static_cast<int>(b->half_h * 2)
            };
            SDL_SetRenderDrawColor(ren, b->r, b->g, b->b, b->a);
            SDL_RenderFillRect(ren, &rect);
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 90);
            SDL_RenderDrawRect(ren, &rect);
        }

        if (state.show_velocity && !b->is_static) {
            float scale = 0.12f;
            int x2 = static_cast<int>(b->position.x + b->velocity.x * scale);
            int y2 = static_cast<int>(b->position.y + b->velocity.y * scale);
            SDL_SetRenderDrawColor(ren, 255, 90, 90, 220);
            SDL_RenderDrawLine(ren,
                static_cast<int>(b->position.x), static_cast<int>(b->position.y), x2, y2);
        }
    }

    // Left panel
    SDL_SetRenderDrawColor(ren, 12, 16, 28, 240);
    SDL_Rect panel = {0, 0, 300, WINDOW_H};
    SDL_RenderFillRect(ren, &panel);
    SDL_SetRenderDrawColor(ren, 0, 190, 240, 200);
    SDL_RenderDrawLine(ren, 300, 0, 300, WINDOW_H);

    draw_text(ren, font, "PHYSICA", 18, 12, 0, 210, 255);
    draw_text(ren, font_sm, "Scientific Physics Laboratory", 18, 48, 100, 170, 210);
    draw_text(ren, font_sm, "v0.1.1  |  Saket Gangulakunti", 18, 68, 80, 130, 170);

    draw_text(ren, font_sm, "EXPERIMENTS", 18, 105, 160, 190, 220);
    for (size_t i = 0; i < state.experiments.size(); ++i) {
        bool sel = (static_cast<int>(i) == state.selected_exp);
        Uint8 r = sel ? 0 : 150;
        Uint8 g = sel ? 220 : 170;
        Uint8 b = sel ? 255 : 190;
        std::string prefix = sel ? "> " : "  ";
        draw_text(ren, font_sm, prefix + state.experiments[i], 18, 128 + static_cast<int>(i) * 20, r, g, b);
    }

    int cy = 310;
    draw_text(ren, font_sm, "CONTROLS", 18, cy, 160, 190, 220);
    draw_text(ren, font_sm, "[1-8] Select experiment", 18, cy + 22, 130, 150, 170);
    draw_text(ren, font_sm, "[Space] Pause / Resume", 18, cy + 42, 130, 150, 170);
    draw_text(ren, font_sm, "[R] Reset experiment", 18, cy + 62, 130, 150, 170);
    draw_text(ren, font_sm, "[T] Toggle trails", 18, cy + 82, 130, 150, 170);
    draw_text(ren, font_sm, "[V] Toggle velocity", 18, cy + 102, 130, 150, 170);
    draw_text(ren, font_sm, "[E] Toggle energy", 18, cy + 122, 130, 150, 170);
    draw_text(ren, font_sm, "[Esc] Quit", 18, cy + 142, 130, 150, 170);

    // Live stats
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    draw_text(ren, font_sm, "SIMULATION", 18, 500, 160, 190, 220);
    oss.str(""); oss << "Bodies: " << state.world.body_count();
    draw_text(ren, font_sm, oss.str(), 18, 522, 110, 190, 150);
    oss.str(""); oss << "Time: " << state.world.simulation_time() << " s";
    draw_text(ren, font_sm, oss.str(), 18, 542, 110, 190, 150);
    oss.str(""); oss << "Steps: " << state.world.step_count();
    draw_text(ren, font_sm, oss.str(), 18, 562, 110, 190, 150);
    oss.str(""); oss << "FPS: " << static_cast<int>(state.fps);
    draw_text(ren, font_sm, oss.str(), 18, 582, 110, 190, 150);

    if (state.show_energy) {
        oss.str(""); oss << "KE: " << state.energy.kinetic;
        draw_text(ren, font_sm, oss.str(), 18, 610, 180, 200, 120);
        oss.str(""); oss << "PE: " << state.energy.potential;
        draw_text(ren, font_sm, oss.str(), 18, 630, 180, 200, 120);
    }

    draw_text(ren, font_sm, state.paused ? "PAUSED" : "RUNNING", 18, 660,
              state.paused ? 255 : 0, state.paused ? 140 : 210, state.paused ? 40 : 100);

    draw_text(ren, font_sm, "GPL-3.0-only  |  Open Source", 18, WINDOW_H - 28, 70, 110, 140);

    SDL_RenderPresent(ren);
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "SDL_Init: " << SDL_GetError() << std::endl;
        return 1;
    }
    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init: " << TTF_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(APP_TITLE,
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window) {
        std::cerr << "Window: " << SDL_GetError() << std::endl;
        TTF_Quit(); SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        std::cerr << "Renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window); TTF_Quit(); SDL_Quit();
        return 1;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    TTF_Font* font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 26);
    TTF_Font* font_sm = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 15);
    if (!font) font = TTF_OpenFont("/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf", 26);
    if (!font_sm) font_sm = TTF_OpenFont("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf", 15);
    if (!font) font = TTF_OpenFont("/usr/share/fonts/truetype/freefont/FreeSansBold.ttf", 26);
    if (!font_sm) font_sm = TTF_OpenFont("/usr/share/fonts/truetype/freefont/FreeSans.ttf", 15);

    AppState state;
    state.experiments = state.world.available_experiments();
    state.world.load_experiment(state.experiments[0]);
    state.trails.resize(48);
    state.last_fps_time = std::chrono::steady_clock::now();

    const float fixed_dt = 1.0f / 120.0f; // higher rate for accuracy
    auto prev = std::chrono::steady_clock::now();

    while (state.running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) state.running = false;
            if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE: state.running = false; break;
                    case SDLK_SPACE: state.paused = !state.paused; break;
                    case SDLK_r:
                        state.world.load_experiment(state.experiments[state.selected_exp]);
                        for (auto& t : state.trails) t.clear();
                        break;
                    case SDLK_t: state.show_trails = !state.show_trails; break;
                    case SDLK_v: state.show_velocity = !state.show_velocity; break;
                    case SDLK_e: state.show_energy = !state.show_energy; break;
                    case SDLK_1: case SDLK_2: case SDLK_3: case SDLK_4:
                    case SDLK_5: case SDLK_6: case SDLK_7: case SDLK_8: {
                        int idx = e.key.keysym.sym - SDLK_1;
                        if (idx >= 0 && idx < static_cast<int>(state.experiments.size())) {
                            state.selected_exp = idx;
                            state.world.load_experiment(state.experiments[idx]);
                            for (auto& t : state.trails) t.clear();
                        }
                        break;
                    }
                    default: break;
                }
            }
        }

        auto now = std::chrono::steady_clock::now();
        float frame_dt = std::chrono::duration<float>(now - prev).count();
        prev = now;
        if (frame_dt > 0.05f) frame_dt = 0.05f;

        if (!state.paused) {
            // Fixed sub-steps for stability
            state.world.step(fixed_dt);
            state.energy = state.world.compute_energy();

            size_t bi = 0;
            for (const auto& bptr : state.world.bodies()) {
                if (bi >= state.trails.size()) break;
                Body* b = bptr.get();
                if (!b->is_static && b->is_active) {
                    state.trails[bi].push_back(b->position);
                    if (state.trails[bi].size() > 200)
                        state.trails[bi].erase(state.trails[bi].begin());
                }
                ++bi;
            }
        }

        state.frame_count++;
        float fps_elapsed = std::chrono::duration<float>(
            std::chrono::steady_clock::now() - state.last_fps_time).count();
        if (fps_elapsed >= 0.4f) {
            state.fps = state.frame_count / fps_elapsed;
            state.frame_count = 0;
            state.last_fps_time = std::chrono::steady_clock::now();
        }

        render(renderer, state, font, font_sm);
    }

    if (font) TTF_CloseFont(font);
    if (font_sm) TTF_CloseFont(font_sm);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
