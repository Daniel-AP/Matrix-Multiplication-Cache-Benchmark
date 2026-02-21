#include "Int_IKJ_Square_Blocked.h"
#include "FillMatInt.h"
#include <benchmark/benchmark.h>

using namespace std;

const int BLOCK = 64;

static void BM_Int_IKJ_Square_Blocked(benchmark::State& state) {

	int n = state.range(0);

	vector<int64_t> A(n * n), B(n * n), C(n * n, 0);

	fillMatInt(A);
	fillMatInt(B);

	for (auto _ : state) {

		state.PauseTiming();
		fill(C.begin(), C.end(), 0);
		state.ResumeTiming();

		for (int ii = 0; ii < n; ii += BLOCK) {
			int mnI = min(n, ii + BLOCK);
			for (int kk = 0; kk < n; kk += BLOCK) {
				int mnK = min(n, kk + BLOCK);
				for (int jj = 0; jj < n; jj += BLOCK) {
					int mnJ = min(n, jj + BLOCK);
					for (int i = ii; i < mnI; i++) {
						for (int k = kk; k < mnK; k++) {
							int64_t Aik = A[i * n + k]; // so that we dont have to jump more than necessary
							for (int j = jj; j < mnJ; j++) {
								C[i * n + j] += Aik * B[k * n + j];
							}
						}
					}
				}
			}
		}

		benchmark::DoNotOptimize(C.data());

	}

	state.SetItemsProcessed(state.iterations() * 2LL * n * n * n);
	state.SetComplexityN(n);

}

BENCHMARK(BM_Int_IKJ_Square_Blocked)
->RangeMultiplier(2)
->Range(64, 2048)
->Unit(benchmark::kMicrosecond)
->Complexity();