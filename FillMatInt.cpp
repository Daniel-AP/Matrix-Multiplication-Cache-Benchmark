#include "FillMatInt.h"
#include <random>

void fillMatInt(std::vector<int64_t>& mat) {

	static std::mt19937 rng(42);
	std::uniform_int_distribution<int64_t> dist(-100, 100);

	for (auto& x : mat) {
		x = dist(rng);
	}

}