#include <cstdlib>
#include <memory>

#include "app_manager.h"
#include "array_list.h"
#include "console.h"
#include "explosion.h"
#include "line.h"
#include "linked_list.h"


void generateOffsets(int count, ArrayList<int>& offsets) {
    offsets.clear();
    for (int i = 0; i < count; ++i) offsets.append(std::rand() % 1000);

    for (std::size_t i = 1; i < offsets.size(); ++i) {
        const int value = offsets.at(i);
        std::size_t position = i;
        while (position > 0 && offsets.at(position - 1) > value) {
            offsets.at(position) = offsets.at(position - 1);
            --position;
        }
        offsets.at(position) = value;
    }
}

int randomRadius(int minimum, int maximum) {
    return minimum + std::rand() % (maximum - minimum + 1);
}

template <typename T>
void eraseFinished(List<std::unique_ptr<T>>& figures) {
    std::size_t index = 0;
    while (index < figures.size()) {
        if (figures.at(index)->isFinished()) {
            figures.remove(index);
        } else {
            ++index;
        }
    }
}


AppManager::AppManager(const Params& params) : params_(params) {}

void AppManager::run() {
    constexpr int frameMs = 10;

    Console::init();
    const int width = Console::getWidth();
    const int height = Console::getHeight();
    const int lineStepMs = 1000 / params_.speed;

    bool exitRequested = false;
    while (!exitRequested) {
        ArrayList<int> offsets;
        generateOffsets(params_.freq, offsets);
        std::size_t nextSpawn = 0;
        int elapsedMs = 0;
        int lineElapsedMs = lineStepMs;
        LinkedList<std::unique_ptr<Line>> activeLines;
        ArrayList<std::unique_ptr<Explosion>> activeExplosions;

        while (true) {
            while (nextSpawn < offsets.size() && elapsedMs >= offsets.at(nextSpawn)) {
                activeLines.append(std::make_unique<Line>(
                    params_.length, width, height, params_.epilepsy));
                ++nextSpawn;
            }

            while (lineElapsedMs >= lineStepMs) {
                lineElapsedMs -= lineStepMs;
                for (std::size_t i = 0; i < activeLines.size(); ++i) {
                    Line& line = *activeLines.at(i);
                    int x = 0;
                    int y = 0;
                    if (std::rand() % 1000 < params_.explosionProbability &&
                        line.explode(x, y)) {
                        activeExplosions.append(std::make_unique<Explosion>(
                            x, y,
                            randomRadius(params_.minExplosionRadius, params_.maxExplosionRadius),
                            width, height));
                    }
                    line.advance();
                }
                eraseFinished(activeLines);
            }

            for (std::size_t i = 0; i < activeExplosions.size(); ++i) {
                activeExplosions.at(i)->advance(frameMs);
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
