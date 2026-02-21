#include "Int_IJK_Square.h"
#include "FillMatInt.h"
#include <benchmark/benchmark.h>

using namespace std;

static void BM_Int_IJK_Square(benchmark::State& state) {

	int n = state.range(0);

	vector<int64_t> A(n * n), B(n * n), C(n * n, 0);

	fillMatInt(A);
	fillMatInt(B);

	for(auto _: state) {

		state.PauseTiming();
		fill(C.begin(), C.end(), 0);
		state.ResumeTiming();

		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				for (int k = 0; k < n; k++) {
					C[i * n + j] += A[i * n + k] * B[k * n + j];
				}
			}
		}

		benchmark::DoNotOptimize(C.data());

	}

	state.SetItemsProcessed(state.iterations() * 2LL * n * n * n);
	state.SetComplexityN(n);

}

BENCHMARK(BM_Int_IJK_Square)
	->RangeMultiplier(2)
	->Range(64, 2048)
	->Unit(benchmark::kMicrosecond)
	->Complexity();