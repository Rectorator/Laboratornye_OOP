#include "app_manager.h"
#include "console.h"
#include "line.h"


std::vector<int> generateOffsets(int n) {
	std::vector<int> offs(n);
	for (int i = 0; i < n; ++i) offs[i] = std::rand() % 1000;
	std::sort(offs.begin(), offs.end());
	return offs;
}

AppManager::AppManager(const Params& params) : params_(params) {}

void AppManager::run() {
	Console::init();
	int width  = Console::getWidth();
	int height = Console::getHeight();
	int delayMs = 1000 / params_.speed;

	bool exitRequested = false;

	while (!exitRequested) {
        std::vector<int> offsets = generateOffsets(params_.freq);
        std::size_t nextSpawn = 0;
        int elapsedMs = 0;

        std::vector<Line*> active;

        while (true) {
            while (nextSpawn < offsets.size() && elapsedMs >= offsets[nextSpawn]) {
                active.push_back(new Line(params_.length, width, height,
                                          params_.epilepsy));
                ++nextSpawn;
            }

            for (Line* ln : active) ln->advance();

            for (auto it = active.begin(); it != active.end(); ) {
                if ((*it)->isFinished()) {
                    delete *it;
                    it = active.erase(it);
                } else {
                    ++it;
                }
            }

            if (Console::escPressed()) { exitRequested = true; break; }

            if (nextSpawn == offsets.size() && active.empty()) break;

            Console::sleepMs(delayMs);
            elapsedMs += delayMs;
        }

        for (Line* ln : active) delete ln;
        active.clear();
    }

	Console::shutdown();
}
