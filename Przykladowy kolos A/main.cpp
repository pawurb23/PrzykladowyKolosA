#include "zbior.h"
#include "test.cpp"
#include <vector>
#include <random>
#include <algorithm>
#include <iterator> 
#include <iostream> 

void wypisz(const std::vector<Zbior>& vec, const char* tytul)
{
	std::cout << "--- " << tytul << " ---\n";
	for (size_t i = 0; i < vec.size(); ++i)
	{
		std::cout << "Indeks " << i
			<< " | Srednia: " << static_cast<double>(vec[i])
			<< " | Max: " << vec[i].maksimum() << "\n";
	}
	std::cout << "\n";
}

int main()
{
	testKonstruktoraKopiujacego();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<size_t> distVecLen(10, 20);
	std::uniform_int_distribution<size_t> distSetSize(30, 50);

	size_t vectorLength = distVecLen(gen);
	std::vector<Zbior> wektorZbiorow;
	wektorZbiorow.reserve(vectorLength);

	std::generate_n(std::back_inserter(wektorZbiorow), vectorLength, [&]() {
		return Zbior(distSetSize(gen), 0.0, 100.0);
		});

	std::cout << "Wygenerowano " << wektorZbiorow.size() << " zbiorow.\n\n";

	std::sort(wektorZbiorow.begin(), wektorZbiorow.end(), KomparatorZbiorow());
	wypisz(wektorZbiorow, "Sortowanie 1 (Funktor: n -> srednia)");

	std::sort(wektorZbiorow.begin(), wektorZbiorow.end(), [](const Zbior& l, const Zbior& r) {
		return l.maksimum() > r.maksimum();
		});
	wypisz(wektorZbiorow, "Sortowanie 2 (Lambda: max element malejaco)");

	return 0;
}