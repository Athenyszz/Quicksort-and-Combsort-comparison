#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

struct TestData { 
	std::vector<int> sizes;
	int testsPerSize;

	void setSizes(std::vector<int> newSizes) {
		sizes = newSizes;
	}
	void setTestsPerSize(int newTestsPerSize) {
		testsPerSize = newTestsPerSize;
	}
};

TestData testData;

void combSort(std::vector<int>& arr) {
	int gap = arr.size();
	int left, right; // right replaces left + gap
	bool swapped = false;
	while (gap > 1 || swapped) {
		gap = std::max(1, gap * 10 / 13); // shrinking gap by 1.3; if value < 1, assign 1
		swapped = false;
		for (left = 0, right = gap; right < arr.size(); left++, right++) {
			if (arr[left] > arr[right]) {
				std::swap(arr[left], arr[right]);
				swapped = true;
			}
		}
	}
}

int partition(std::vector<int>& arr, int low, int high) {
	int pivot = arr[(low + high) / 2];
	int left = low;
	int right = high;
	while (true) {
		while (arr[left] < pivot) // searching for element >= pivot from the left
			left++;
		while (arr[right] > pivot) // searching for element <= pivot from the right
			right--;
		if (left >= right) { // ending while if indexes crossed
			return right;
		}
		std::swap(arr[left], arr[right]);
		left++; right--;
	}
}

void quickSort(std::vector<int>& arr, int low, int high) {
	if (low < high) {
		int pi = partition(arr, low, high);
		quickSort(arr, low, pi);
		quickSort(arr, pi + 1, high);
	}
}

class TestGenerator {
	std::mt19937 rng;
public:
	TestGenerator() : rng(std::chrono::high_resolution_clock::now().time_since_epoch().count()) {}

	std::vector<int> generateRandomArray(int size, int max) {
		std::vector<int> arr(size);
		std::uniform_int_distribution<int> dist(1, max);
		for (int i = 0; i < size; i++)
			arr[i] = dist(rng);
		return arr;
	}

	std::vector<int> generateSortedArray(int size, int max) {
		std::vector<int> arr(size);
		std::uniform_int_distribution<int> dist(1, max);
		for (int i = 0; i < size; i++)
			arr[i] = dist(rng);
		std::sort(arr.begin(), arr.end());
		return arr;
	}

	std::vector<int> generateReverseSortedArray(int size, int max) {
		std::vector<int> arr(size);
		std::uniform_int_distribution<int> dist(1, max);
		for (int i = 0; i < size; i++)
			arr[i] = dist(rng);
		std::sort(arr.begin(), arr.end());
		std::reverse(arr.begin(), arr.end());
		return arr;
	}
};

class Measurement {
public:
	template<typename Func>
	static double measureTime(Func&& func) {
		std::chrono::high_resolution_clock::time_point start;
		std::chrono::high_resolution_clock::time_point end;
		std::chrono::duration<double, std::milli> duration;
		start = std::chrono::high_resolution_clock::now();
		func();
		end = std::chrono::high_resolution_clock::now();
		duration = end - start;
		return duration.count();
	}

	static void runTestsOnRandomArray() {
		TestGenerator generator;
		std::vector<int> sizes = testData.sizes;
		int testsPerSize = testData.testsPerSize;

		std::cout << "Test on random array (" << testsPerSize << " tests per size)\n";

		for (int size : sizes) {
			double totalCombTime = 0.0;
			double totalQuickTime = 0.0;
			double totalBuiltinSortTime = 0.0;

			for (int test = 0; test < testsPerSize; test++) {
				std::vector<int> testArray = generator.generateRandomArray(size, size * 50);

				std::vector<int> combArray = testArray;
				totalCombTime += measureTime([&combArray]() {
					combSort(combArray);
				});
				
				std::vector<int> quickArray = testArray;
				totalQuickTime += measureTime([&quickArray]() {
					quickSort(quickArray, 0, quickArray.size() - 1);
				});

				std::vector<int> builtinSortArray = testArray;
				totalBuiltinSortTime += measureTime([&builtinSortArray]() {
					std::sort(builtinSortArray.begin(), builtinSortArray.end());
				});

			}

			double avgCombTime = totalCombTime / testsPerSize;
			double avgQuickTime = totalQuickTime / testsPerSize;
			double avgBuiltinSortTime = totalBuiltinSortTime / testsPerSize;

			std::cout << "Size " << size << " | Comb Sort: " << avgCombTime
				<< " ms | Quick Sort: " << avgQuickTime << " ms" << " | std::sort: "
				<< avgBuiltinSortTime << " ms\n";
		}
	}

	static void runTestsOnSortedArray() {
		TestGenerator generator;
		std::vector<int> sizes = testData.sizes;
		int testsPerSize = testData.testsPerSize;

		std::cout << "Test on sorted array (" << testsPerSize << " tests per size)\n";

		for (int size : sizes) {
			double totalCombTime = 0.0;
			double totalQuickTime = 0.0;
			double totalBuiltinSortTime = 0.0;

			for (int test = 0; test < testsPerSize; test++) {
				std::vector<int> testArray = generator.generateSortedArray(size, size * 50);

				std::vector<int> combArray = testArray;
				totalCombTime += measureTime([&combArray]() {
					combSort(combArray);
					});

				std::vector<int> quickArray = testArray;
				totalQuickTime += measureTime([&quickArray]() {
					quickSort(quickArray, 0, quickArray.size() - 1);
					});

				std::vector<int> builtinSortArray = testArray;
				totalBuiltinSortTime += measureTime([&builtinSortArray]() {
					std::sort(builtinSortArray.begin(), builtinSortArray.end());
					});

			}

			double avgCombTime = totalCombTime / testsPerSize;
			double avgQuickTime = totalQuickTime / testsPerSize;
			double avgBuiltinSortTime = totalBuiltinSortTime / testsPerSize;

			std::cout << "Size " << size << " | Comb Sort: " << avgCombTime
				<< " ms | Quick Sort: " << avgQuickTime << " ms" << " | std::sort: "
				<< avgBuiltinSortTime << " ms\n";
		}
	}

	static void runTestsOnReverseSortedArray() {
		TestGenerator generator;
		std::vector<int> sizes = testData.sizes;
		int testsPerSize = testData.testsPerSize;

		std::cout << "Test on reverse sorted array (" << testsPerSize << " tests per size)\n";

		for (int size : sizes) {
			double totalCombTime = 0.0;
			double totalQuickTime = 0.0;
			double totalBuiltinSortTime = 0.0;

			for (int test = 0; test < testsPerSize; test++) {
				std::vector<int> testArray = generator.generateReverseSortedArray(size, size * 50);

				std::vector<int> combArray = testArray;
				totalCombTime += measureTime([&combArray]() {
					combSort(combArray);
					});

				std::vector<int> quickArray = testArray;
				totalQuickTime += measureTime([&quickArray]() {
					quickSort(quickArray, 0, quickArray.size() - 1);
					});

				std::vector<int> builtinSortArray = testArray;
				totalBuiltinSortTime += measureTime([&builtinSortArray]() {
					std::sort(builtinSortArray.begin(), builtinSortArray.end());
					});

			}

			double avgCombTime = totalCombTime / testsPerSize;
			double avgQuickTime = totalQuickTime / testsPerSize;
			double avgBuiltinSortTime = totalBuiltinSortTime / testsPerSize;

			std::cout << "Size " << size << " | Comb Sort: " << avgCombTime
				<< " ms | Quick Sort: " << avgQuickTime << " ms" << " | std::sort: "
				<< avgBuiltinSortTime << " ms\n";
		}
	}
};

int main() {

	testData.setSizes({ 10,20,50,100,200,500,1000,2000,5000,10000 });
	testData.setTestsPerSize(1000);

	Measurement::runTestsOnRandomArray();
	std::cout << "\n";
	Measurement::runTestsOnSortedArray();
	std::cout << "\n";
	Measurement::runTestsOnReverseSortedArray();


	return 0;
}