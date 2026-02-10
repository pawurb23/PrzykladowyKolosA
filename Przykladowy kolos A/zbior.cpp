#include "zbior.h"
#include <new>
#include <random>
#include <cassert>
#include <cmath>

void Zbior::alokuj(int n)
{
	assert(n > 0);
	m_elementy = new(std::nothrow) double[n]{};
	m_liczbaElementow = n;

}

void Zbior::zwolnij()
{
	delete[] m_elementy;
}

Zbior::Zbior(size_t liczElem, double dGran, double gGran)
: m_dolnaGranica(dGran), m_gornaGranica(gGran)
{
	alokuj(liczElem);
	std::uniform_real_distribution<double> zakres(dGran, gGran);
	std::random_device generator;
	for (int elem = 0; elem < liczElem; elem++)
		m_elementy[elem] = zakres(generator);
}

Zbior::operator double() const {
	
	if (m_liczbaElementow == 0)	return 0.0;

	double suma = 0.0;
	for (size_t i = 0; i < m_liczbaElementow; ++i) { suma += m_elementy[i];	}
	return suma / m_liczbaElementow;
}

bool operator==(const Zbior& l, const Zbior& r) {
	
	if (l.m_liczbaElementow != r.m_liczbaElementow)
		return false;

	double sredniaL = (double)l;
	double sredniaR = (double)r;

	return std::abs(sredniaL - sredniaR) <= 1e-6;
}

bool operator!=(const Zbior& l, const Zbior& r) { return !(l == r); }

Zbior::Zbior(const Zbior& other)
    : m_dolnaGranica(other.m_dolnaGranica), m_gornaGranica(other.m_gornaGranica)
{
    alokuj(other.m_liczbaElementow);

    if (m_elementy && other.m_elementy)
    {
        std::copy(other.m_elementy, other.m_elementy + m_liczbaElementow, m_elementy);

        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(m_elementy, m_elementy + m_liczbaElementow, g);
    }
}

Zbior::Zbior(Zbior&& other) noexcept
    : m_dolnaGranica(other.m_dolnaGranica), m_gornaGranica(other.m_gornaGranica),
    m_liczbaElementow(other.m_liczbaElementow), m_elementy(other.m_elementy)
{
    other.m_elementy = nullptr;
    other.m_liczbaElementow = 0;
}

Zbior& Zbior::operator=(const Zbior& other)
{
    if (this == &other) return *this;

    zwolnij();

    m_dolnaGranica = other.m_dolnaGranica;
    m_gornaGranica = other.m_gornaGranica;

    alokuj(other.m_liczbaElementow);

    if (m_elementy && other.m_elementy)
    {
        std::copy(other.m_elementy, other.m_elementy + m_liczbaElementow, m_elementy);

        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(m_elementy, m_elementy + m_liczbaElementow, g);
    }

    return *this;
}

Zbior& Zbior::operator=(Zbior&& other) noexcept
{
    if (this == &other) return *this;

    zwolnij();

    m_elementy = other.m_elementy;
    m_liczbaElementow = other.m_liczbaElementow;
    m_dolnaGranica = other.m_dolnaGranica;
    m_gornaGranica = other.m_gornaGranica;

    other.m_elementy = nullptr;
    other.m_liczbaElementow = 0;

    return *this;
}

bool KomparatorZbiorow::operator()(const Zbior& l, const Zbior& r) const
{
    if (l.m_liczbaElementow != r.m_liczbaElementow) { return l.m_liczbaElementow < r.m_liczbaElementow; }

    return static_cast<double>(l) < static_cast<double>(r);
}

double Zbior::maksimum() const
{
    if (m_liczbaElementow == 0) return 0.0;

    double max = m_elementy[0];
    for (size_t i = 1; i < m_liczbaElementow; ++i)
    {
        if (m_elementy[i] > max)
            max = m_elementy[i];
    }
    return max;
}