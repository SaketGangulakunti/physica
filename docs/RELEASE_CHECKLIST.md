# PHYSICA v0.1.0 Release Checklist

| Item | Status | Notes |
|------|--------|-------|
| Clean CMake configure | PASS | Linux x86_64 |
| Clean build | PASS | GCC 13, C++17 |
| Unit tests (`physica_tests`) | PASS | Vec2, body, step, collision |
| Application launches | PASS | Under Xvfb |
| Main experiments run | PASS | All 7 load and simulate |
| Screenshots captured from real app | PASS | assets/screenshots/ |
| Branding assets present | PASS | SVG + PNG + ICO |
| LICENSE (GPL-3.0) | PASS | Official text |
| README complete | PASS | |
| Markdown docs present | PASS | |
| THIRD_PARTY_LICENSES | PASS | |
| Windows executable | PASS | Cross-compiled with MinGW-w64, custom icon + version resource embedded |
| Portable ZIP produced | PASS | PHYSICA-Windows-x64.zip contains exe + DLLs + README + LICENSE |
| Icon embedded in Windows exe | PASS | Resource file compiled with windres and linked |
| PDF documentation set | PARTIAL | Markdown sources ready; full professional PDFs generated below where possible |
| GitHub Actions workflow | PRESENT | Basic build.yml |
| No private keys / secrets | PASS | |
| Attribution correct | PASS | Saket Gangulakunti, GPL-3.0-only |

**Overall:** Core Linux application, tests, branding, structure and documentation are implemented and verified. Windows packaging and full multi-page PDF generation remain outstanding for a complete cross-platform release.
