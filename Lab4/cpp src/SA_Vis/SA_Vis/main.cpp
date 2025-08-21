#define SFML_STATIC
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <time.h>
#include <iostream>
#include <vector>
#include <fstream>

inline constexpr unsigned int W = 512;
inline constexpr unsigned int H = 512;

struct ivec2 {
    int x;
    int y;
};

bool* InitializeDataArray(float d) {
    bool* pixels = new bool[W * H];

    for (int i = 0; i < W * H; i++)
        pixels[i] = rand() % 11 <= d * 10;

    return pixels;
}

void SetPixels(uint8_t* pixels, bool* data) {
    for (int i = 0; i < W * H * 4; i += 4) {
        pixels[i] = data[i/4] ? 0 : 255;
        pixels[i+1] = data[i / 4] ? 0 : 255;
        pixels[i+2] = data[i / 4] ? 0 : 255;
        pixels[i+3] = 255;
    }
}

std::vector<std::vector<double>> pull               { { 0, -1,  0}, 
                                                      {-1,  0, -1}, 
                                                      { 0, -1,  0} };

std::vector<std::vector<double>> push               { {0, 1, 0}, 
                                                      {1, 0, 1}, 
                                                      {0, 1, 0} };

std::vector<std::vector<double>> linesHorizontal    { { 1, 1,  1}, 
                                                      {-1, 0, -1}, 
                                                      { 1, 1,  1} };

std::vector<std::vector<double>> linesDiagonal      { {-1,   0.5,  1  }, 
                                                      {-0.5, 0,   -0.5}, 
                                                      { 1,   0.5, -1  } };

std::vector<std::vector<double>> grid               { {-1, 0, -1, 0, -1}, 
                                                      { 0, 1,  0, 1,  0}, 
                                                      {-1, 0,  0, 0, -1}, 
                                                      { 0, 1,  0, 1,  0}, 
                                                      {-1, 0, -1, 0, -1} };


std::vector<double> energyLevels{};

double CalculateCellEnergy(ivec2 origin, const bool* data, const std::vector<std::vector<double>>& energyFunc) {
    ivec2 rad{ energyFunc[0].size() / 2, energyFunc.size() / 2 };

    bool originState = data[origin.y * W + origin.x];
    double energy = 0.0;

    for (int offX = -rad.x; offX <= rad.x; ++offX) {
        for (int offY = -rad.y; offY <= rad.y; ++offY) {
            if (offX == 0 && offY == 0) continue;
            int x = origin.x + offX;
            int y = origin.y + offY;

            if (x >= 0 && x < W && y >= 0 && y < H) {
                energy += (data[y * W + x] == originState ? 1 : -1) * energyFunc[rad.y + offY][rad.x + offX];
            }
        }
    }
    return energy;
}

double CalculateTotalEnergy(const bool* data, const std::vector<std::vector<double>>& energyFunc) {
    double energy = 0.0;

    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            energy += CalculateCellEnergy({ x, y }, data, energyFunc);
        }
    }
    return energy;
}

std::vector<ivec2> GetPointsToSwap(const bool* data) {
    ivec2 p1{ rand() % W, rand() % H };
    ivec2 p2{ rand() % W, rand() % H };

    while (data[p1.y * W + p1.x] == data[p2.y * W + p2.x]) {
        p2.x = rand() % W;
        p2.y = rand() % H;
    }
    return { p1, p2 };
}

double SwapPointsAndCheckEnergy(bool* data, const std::vector<std::vector<double>>& energyFunc, const std::vector<ivec2>& pointsToSwap) {
    ivec2 rad{ energyFunc[0].size() / 2, energyFunc.size() / 2 };

    double deltaE = 0;
    for (const auto& p : pointsToSwap) {
        for (int offX = -rad.x; offX <= rad.x; ++offX) {
            for (int offY = -rad.y; offY <= rad.y; ++offY) {
                int x = p.x + offX;
                int y = p.y + offY;

                if (x >= 0 && x < W && y >= 0 && y < H) {
                    deltaE -= CalculateCellEnergy(p, data, energyFunc);
                }
            }
        }
    }

    for (const auto& p : pointsToSwap)
        data[p.y * W + p.x] = !data[p.y * W + p.x];

    for (const auto& p : pointsToSwap) {
        for (int offX = -rad.x; offX <= rad.x; ++offX) {
            for (int offY = -rad.y; offY <= rad.y; ++offY) {
                int x = p.x + offX;
                int y = p.y + offY;

                if (x >= 0 && x < W && y >= 0 && y < H) {
                    deltaE += CalculateCellEnergy(p, data, energyFunc);
                }
            }
        }
    }
    return deltaE;
}

std::string TfuncName(int i) {
    switch (i) {
    case 1: return "grid";
    case 2: return "push";
    case 3: return "pull";
    case 4: return "linesDiagonal";
    case 5: return "linesHorizontal";
    default: return "unknown";
    }
}

#include <bitset>

int main() {
    int ef;
    double d, k, T0;
    std::cout << "Podaj funkcje energii [grid=1 / push=2 / pull=3 / linesDiagonal=4 / linesHorizontal=5]: ";
    std::cin >> ef;
    std::cout << "Podaj gestosc punktow: ";
    std::cin >> d;
    std::cout << "Podaj T0: ";
    std::cin >> T0;
    std::cout << "Podaj wsp. spadku temp. k (T = k*T): ";
    std::cin >> k;

    srand(time(NULL));
    std::vector<std::vector<double>> energyFunc;
    if (ef == 1) energyFunc = grid;
    else if (ef == 2) energyFunc = push;
    else if (ef == 3) energyFunc = pull;
    else if (ef == 4) energyFunc = linesDiagonal;
    else if (ef == 5) energyFunc = linesHorizontal;
    else {
        std::cout << "Nieprawid³owa funkcja energii!\n";
        return -1;
    }

    sf::RenderWindow window(sf::VideoMode(W*2, H*2), "Annealing");

    bool* data = InitializeDataArray(d);

    uint8_t* pixels = new uint8_t[W*H*4];

    SetPixels(pixels, data);

    sf::Texture texture;
    texture.create(W, H);
    texture.update(pixels);
    sf::Sprite sprite(texture);
    sprite.setScale({ 2,2 });
    
    double T = T0;
    double currEnergy = CalculateTotalEnergy(data, energyFunc);

    std::vector<double> energies{};

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        T = T * k;
        if (T > 0.001) {
            window.setTitle("Efunc: " + TfuncName(ef) + " | T0 = " + std::to_string(T0) + " | T = " + std::to_string(T) + " | k = " + std::to_string(k));
            for (int i = 0; i < W*100; ++i) {
                const auto& points = GetPointsToSwap(data);

                double dE = SwapPointsAndCheckEnergy(data, energyFunc, points);

                if (dE < 0) {
                    currEnergy += dE;
                }
                else {
                    if (rand() / (double)RAND_MAX < exp(-dE / T)) {
                        currEnergy += dE;
                    }
                    else {
                        for (const auto& p : points)
                            data[p.y * W + p.x] = !data[p.y * W + p.x];
                    }
                }
                energies.push_back(currEnergy);
                if (i % 1000 == 0) {
                    SetPixels(pixels, data);
                    texture.update(pixels);
                    window.clear();
                    window.draw(sprite);
                    window.display();
                }
            }
            SetPixels(pixels, data);
            texture.update(pixels);
        }

        window.clear();
        window.draw(sprite);
        window.display();
    }

    std::ofstream output_file("./results.txt");
    std::ostream_iterator<double> output_iterator(output_file, "\n");
    std::copy(energies.begin(), energies.end(), output_iterator);

    std::cout << "Energy values coppied into results.txt!";

    delete[] data;
    delete[] pixels;
}