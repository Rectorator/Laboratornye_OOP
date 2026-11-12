#include <algorithm>
#include <cstdlib>
#include <memory>
#include <vector>

#include "app_manager.h"
#include "console.h"
#include "explosion.h"
#include "line.h"


std::vector<int> generateOffsets(int count) {
    std::vector<int> offsets(count);
    for (int& offset : offsets) offset = std::rand() % 1000;
    std::sort(offsets.begin(), offsets.end());
    return offsets;
}

int randomRadius(int minimum, int maximum) {
    return minimum + std::rand() % (maximum - minimum + 1);
}

template <typename T>
void eraseFinished(std::vector<std::unique_ptr<T>>& figures) {
    auto it = figures.begin();
    while (it != figures.end()) {
        if ((*it)->isFinished()) {
            it = figures.erase(it);
        } else {
            ++it;}
}}


AppManager::AppManager(const Params& params) : params_(params) {}

void AppManager::run() {
    constexpr int frameMs = 10;

    Console::init();
    const int width = Console::getWidth();
    const int height = Console::getHeight();
    const int lineStepMs = 1000 / params_.speed;

    bool exitRequested = false;
    while (!exitRequested) {
        const std::vector<int> offsets = generateOffsets(params_.freq);
        std::size_t nextSpawn = 0;
        int elapsedMs = 0;
        int lineElapsedMs = lineStepMs;
        std::vector<std::unique_ptr<Line>> activeLines;
        std::vector<std::unique_ptr<Explosion>> activeExplosions;

        while (true) {
            while (nextSpawn < offsets.size() && elapsedMs >= offsets[nextSpawn]) {
                activeLines.push_back(std::make_unique<Line>(
                    params_.length, width, height, params_.epilepsy));
                ++nextSpawn;
            }

            while (lineElapsedMs >= lineStepMs) {
                lineElapsedMs -= lineStepMs;
                for (const std::unique_ptr<Line>& line : activeLines) {
                    int x = 0;
                    int y = 0;
                    if (std::rand() % 1000 < params_.explosionProbability &&
                        line->explode(x, y)) {
                        activeExplosions.push_back(std::make_unique<Explosion>(
                            x, y,
                            randomRadius(params_.minExplosionRadius, params_.maxExplosionRadius),
                            width, height));
                    }
                    line->advance();
                }
                eraseFinished(activeLines);
            }

            for (const std::unique_ptr<Explosion>& explosion : activeExplosions) {
                explosion->advance(frameMs);
            }
            eraseFinished(activeExplosions);

            if (Console::escPressed()) {
                exitRequested = true;
                break;
            }
            if (nextSpawn == offsets.size() && activeLines.empty() && activeExplosions.empty()) {
                break;
            }

            Console::sleepMs(frameMs);
            elapsedMs += frameMs;
            lineElapsedMs += frameMs;
        }
    }

    Console::shutdown();
}
