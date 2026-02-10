#include "zbior.h"
#include <iostream>
#include <vector>
#include <algorithm> 
#include <cassert>   

void testKonstruktoraKopiujacego()
{
    std::cout << "Rozpoczynanie testu konstruktora kopiujacego..." << std::endl;

    size_t rozmiar = 100;
    Zbior original(rozmiar, 0.0, 100.0);

    Zbior kopia = original;

    assert(original.m_elementy != kopia.m_elementy);
    std::cout << "[OK] Adresy pamieci sa rozne (kopia gleboka)." << std::endl;

    assert(original.m_liczbaElementow == kopia.m_liczbaElementow);
    std::cout << "[OK] Rozmiary zbiorow sa identyczne." << std::endl;

    bool kolejnoscZmieniona = false;
    for (size_t i = 0; i < rozmiar; ++i)
    {
        if (original.m_elementy[i] != kopia.m_elementy[i])
        {
            kolejnoscZmieniona = true;
            break;
        }
    }
    assert(kolejnoscZmieniona);
    std::cout << "[OK] Kolejnosc elementow w kopii jest zmieniona." << std::endl;

    std::vector<double> vecOryginal(original.m_elementy, original.m_elementy + rozmiar);
    std::vector<double> vecKopia(kopia.m_elementy, kopia.m_elementy + rozmiar);

    std::sort(vecOryginal.begin(), vecOryginal.end());
    std::sort(vecKopia.begin(), vecKopia.end());

    assert(vecOryginal == vecKopia);
    std::cout << "[OK] Zbiory zawieraja identyczny zestaw wartosci (po posortowaniu)." << std::endl;

    std::cout << "Test zakonczony sukcesem!" << std::endl;
}