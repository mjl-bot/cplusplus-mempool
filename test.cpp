#include"fixed_length_mempool.h"


void test_mempool() {
	FixedLengthMempool<int> mempool;
	const int N = 1000000;
	std::vector<int*> ptrs;
	ptrs.reserve(N);

	size_t begin1 = clock();
	for (int i = 0; i < N; ++i) {
		int* p = new int;
		*p = i;
		ptrs.push_back(p);
	}
	for (int i = 0; i < N; ++i) {
		delete ptrs[i];
	}
	ptrs.clear();
	size_t end1 = clock();



	size_t begin2 = clock();
	// Allocate memory using mempool
	for (int i = 0; i < N; ++i) {
		int* p = mempool.allocate();
		*p = i;
		ptrs.push_back(p);
	}

	// Deallocate memory using mempool
	for (int i = 0; i < N; ++i) {
		mempool.Delete(ptrs[i]);
	}
	std::cout << "Mempool test completed successfully." << std::endl;
	size_t end2 = clock();

	std::cout << "Standard new/delete time: " << (end1 - begin1) << " clock ticks." << std::endl;
	std::cout << "Mempool allocate/Delete time: " << (end2 - begin2) << " clock ticks." << std::endl;
}	

int main() {
	test_mempool();
	return 0;
}