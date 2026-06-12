/**
 * Circle Map — Quasiperiodic Chaos & Mode Locking 🦋
 * 
 * Arnold Tongue: θ_{n+1} = θ_n + Ω - (K/2π)·sin(2πθ_n)  (mod 1)
 * 
 * Compile with SDL2 for graphics, or without for text mode:
 *   g++ -O3 -std=c++17 -DHEADLESS circle_map.cpp -o circle_map_text
 *   cmake -B build && cmake --build build   (with SDL2)
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <cstring>

#ifdef HEADLESS
int main() {
    std::cout << "🦋 Circle Map — Quasiperiodic Chaos & Mode Locking\n";
    std::cout << "================================================\n\n";
    
    constexpr int STEPS = 40;
    constexpr int ITER = 200;
    constexpr int PLOT = 100;
    const float PI = 3.14159265f;
    
    const float PIv = 3.14159265f;
    auto cm = [PIv](float th, float o, float k) {
        th += o - (k/(2*PIv)) * std::sin(2*PIv*th);
        return std::fmod(th, 1.0f);
    };
    
    auto rot_num = [&](float o, float k) {
        float th = 0.5f;
        for (int i=0;i<ITER;++i) th = cm(th,o,k);
        float r=0.0f, prev=th;
        for (int i=0;i<PLOT;++i) {
            float next = cm(prev, o, k);
            float d = next - prev;
            if (d < 0) d += 1.0f;
            r += d;
            prev = next;
        }
        return r / PLOT;
    };
    
    // Arnold Tongue ASCII map
    std::cout << "Arnold Tongue Parameter Space (K=y, Ω=x)\n";
    std::cout << "Legend: @ = mode-locked | . = quasiperiodic | # = chaotic\n\n";
    
    for (int yi = 0; yi < STEPS; ++yi) {
        float K = 0.92f * (1.0f - float(yi)/STEPS);
        for (int xi = 0; xi < STEPS*2; ++xi) {
            float omega = 0.02f + 0.96f * float(xi)/(STEPS*2);
            float r = rot_num(omega, K);
            
            bool locked = false;
            float rationals[] = {1.0f, 0.5f, 0.333f, 0.25f, 0.667f, 0.75f, 0.2f, 0.4f};
            for (float q : rationals) {
                if (std::abs(r - q) < 0.03f) { locked = true; break; }
            }
            
            float dev = 0.0f;
            float th = 0.5f;
            for (int i=0;i<ITER;++i) th = cm(th,omega,K);
            for (int i=0;i<PLOT;++i) {
                float prev=th;
                for (int j=0;j<10;++j) th = cm(th,omega,K);
                float d = std::abs(th - prev);
                if (d > 0.5f) d = 1.0f - d;
                dev += d;
            }
            dev /= 10.0f;
            
            char c = locked ? '@' : (dev < 0.05f ? '#' : '.');
            std::cout << c;
        }
        std::cout << " | K=" << std::fixed << std::setprecision(2) << K << "\n";
    }
    
    std::cout << "\n";
    for (int i=0;i<STEPS*2;i+=4) std::cout << " ";
    std::cout << "Ω →\n\n";
    
    // Bifurcation diagram (text)
    std::cout << "Bifurcation Diagram (Ω=0.618034 φ-1, K 0→0.92)\n";
    std::cout << "Shows rotation number vs nonlinearity strength:\n\n";
    
    float golden = 0.618034f;
    for (int xi = 0; xi < 60; ++xi) {
        float K = 0.92f * xi / 60.0f;
        float r = rot_num(golden, K);
        int bar = int(r * 40);
        std::cout << "K=" << std::setw(4) << std::setprecision(2) << K 
                  << " ρ=" << std::setw(5) << std::setprecision(3) << r << " ";
        for (int b=0;b<bar;++b) std::cout << "█";
        std::cout << "\n";
    }
    
    std::cout << "\nKey: @=mode-locked  #=chaos  .=quasiperiodic\n";
    std::cout << "Ω=0.618034 (golden ratio conjugate) is remarkably robust!\n";
    std::cout << "K_c ≈ 0.9719 where chaos fully sets in for Ω=0.5\n";
    
    return 0;
}

#else

#include <SDL2/SDL.h>
constexpr int W = 960, H = 720;
constexpr float PI = 3.14159265f;

inline float circle_map(float theta, float omega, float k) {
    theta += omega - (k / (2 * PI)) * std::sin(2 * PI * theta);
    return std::fmod(theta, 1.0f);
}
inline int ty(float v) { return int((1.0f - v) * (H - 1)); }

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("Circle Map — Mode Locking & Chaos", 
                                        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, W, H, 0);
    SDL_Renderer* r = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    
    SDL_SetRenderDrawColor(r, 8, 4, 18, 255);
    SDL_RenderClear(r);
    
    const int COLS = 480;
    const int ITER = 120;
    const int ROT_N = 100;
    
    // Arnold tongue: parameter space
    for (int col = 0; col < COLS; ++col) {
        float K = 0.91f * (1.0f - float(col)/COLS);
        float omega = 0.02f + 0.96f * float(col)/COLS;
        
        // Compute rotation number
        float th = 0.5f;
        for (int k=0;k<ITER;++k) th = circle_map(th, omega, K);
        float rot = 0.0f, prev = th;
        for (int k=0;k<ROT_N;++k) {
            float next = circle_map(prev, omega, K);
            float d = next - prev;
            if (d < 0) d += 1.0f;
            rot += d;
            prev = next;
        }
        rot /= ROT_N;
        
        // Mode lock check
        float best = 1.0f;
        float rationals[] = {1.0f, 0.5f, 0.333f, 0.667f, 0.25f, 0.75f, 0.2f, 0.4f, 0.6f};
        for (float q : rationals) {
            float d = std::abs(rot - q);
            if (d < best) best = d;
        }
        
        float locked = (best < 0.025f) ? 1.0f : 0.0f;
        float chaotic = (rot < 0.05f || rot > 0.95f) ? 0.7f : 0.0f;
        
        int x = col * 2;
        
        // Arnold tongue region
        int y_base = int(K / 0.91f * (H/2 - 20)) + 10;
        int h = 2;
        if (locked > 0.5f) {
            SDL_SetRenderDrawColor(r, 255, 200, 50, 255);
        } else if (chaotic > 0.5f) {
            SDL_SetRenderDrawColor(r, 30, 10, 80, 255);
        } else {
            int g = int(30 + 60 * (1 - K/0.91f));
            SDL_SetRenderDrawColor(r, 20, g, 120, 255);
        }
        SDL_RenderDrawLine(r, x, y_base, x+h, y_base);
        
        // Vertical scan at this K — orbit distribution
        float th2 = 0.3f;
        for (int k=0;k<ITER;++k) th2 = circle_map(th2, omega, K);
        
        // Lyapunov-like: sensitivity to perturbation
        float lyap = 0.0f;
        float th3 = th2 + 0.0001f;
        for (int k=0;k<ROT_N;++k) {
            th2 = circle_map(th2, omega, K);
            th3 = circle_map(th3, omega, K);
            float d = std::abs(th3 - th2);
            if (d > 0.5f) d = 1.0f - d;
            lyap += std::log(std::max(d, 1e-8f));
        }
        lyap /= ROT_N;
        
        if (lyap > 0.0f) {
            int y_chaos = int(H * 0.75 + lyap * 50);
            y_chaos = std::max(H/2+10, std::min(H-1, y_chaos));
            Uint8 c = Uint8(std::min(255.0f, lyap * 200));
            SDL_SetRenderDrawColor(r, c, 0, 150 - c/2, 255);
            SDL_RenderDrawPoint(r, x, y_chaos);
        }
    }
    
    // Bottom panels: orbit arcs for different omegas
    float omegas[] = {0.3f, 0.5f, 0.618034f, 0.7f};
    const char* labels[] = {"ω=0.3", "ω=0.5", "ω=φ-1", "ω=0.7"};
    
    for (int i = 0; i < 4; ++i) {
        float omega = omegas[i];
        int base_y = H/2 + 20 + i * 90;
        
        // Background strip
        SDL_SetRenderDrawColor(r, 12, 6, 30, 255);
        SDL_Rect strip = {0, base_y - 35, W/2 - 10, 70};
        SDL_RenderFillRect(r, &strip);
        
        // Orbit time series as wave
        float th = 0.2f;
        for (int xi = 0; xi < W/2 - 20; ++xi) {
            float omega_eff = omega + 0.003f * std::sin(xi * 0.05f);
            th = circle_map(th, omega_eff, 0.7f + i*0.06f);
            int px = 10 + xi;
            int py = base_y + int((th - 0.5f) * 60.0f);
            Uint8 R = 80 + Uint8(175 * (i/3.0f));
            Uint8 G = 80 + Uint8(80 * (1 - i/3.0f));
            SDL_SetRenderDrawColor(r, R, G, 255, 255);
            SDL_RenderDrawPoint(r, px, py);
        }
        
        // Return map on right
        SDL_SetRenderDrawColor(r, 12, 6, 30, 255);
        SDL_Rect rm_rect = {W/2 + 10, base_y - 35, W/2 - 20, 70};
        SDL_RenderFillRect(r, &rm_rect);
        
        // Diagonal
        SDL_SetRenderDrawColor(r, 60, 60, 60, 255);
        SDL_RenderDrawLine(r, W/2+10, base_y+35, W-10, base_y-35);
        
        // Return map curve
        for (int xi = 0; xi < W/2 - 20; ++xi) {
            float th_in = float(xi) / (W/2 - 20);
            float K = 0.7f + i * 0.06f;
            float next = circle_map(th_in, omega, K);
            int px = W/2 + 10 + xi;
            int py = base_y + 35 - int(next * 70);
            Uint8 R = 255 - xi/(W/4);
            Uint8 G = 100 + xi/4;
            SDL_SetRenderDrawColor(r, R, G, 255, 255);
            SDL_RenderDrawPoint(r, px, py);
        }
    }
    
    // Bifurcation for golden ratio
    SDL_SetRenderDrawColor(r, 20, 10, 40, 255);
    SDL_Rect bif = {0, H-100, W, 100};
    SDL_RenderFillRect(r, &bif);
    
    float golden = 0.618034f;
    for (int xi = 0; xi < 480; ++xi) {
        float K = 0.91f * xi / 480.0f;
        float th = golden;
        for (int k=0;k<300;++k) th = circle_map(th, golden, K);
        
        int x = xi * 2;
        for (int j=0;j<60;++j) {
            th = circle_map(th, golden, K);
            int y = H - 100 + int((1.0f - th) * 98);
            Uint8 c = Uint8(100 + 155 * (1 - K/0.91f));
            SDL_SetRenderDrawColor(r, c, c/3, 255, 255);
            SDL_RenderDrawPoint(r, x, y);
        }
    }
    
    SDL_RenderPresent(r);
    
    SDL_Surface* surf = SDL_GetWindowSurface(win);
    SDL_SaveBMP(surf, "circle_map.bmp");
    printf("Saved circle_map.bmp\n");
    
    bool running = true;
    SDL_Event ev;
    while (running) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT || (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE))
                running = false;
        }
        SDL_Delay(100);
    }
    
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
#endif