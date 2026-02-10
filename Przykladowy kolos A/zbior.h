#pragma once

struct KomparatorZbiorow;

class Zbior
{
	size_t m_liczbaElementow = 0;
	double* m_elementy = nullptr;
	double m_dolnaGranica = 0;
	double m_gornaGranica = 0;
	void alokuj(int);
	void zwolnij();
public:
	Zbior(size_t liczElem, double dGran, double gGran);
	~Zbior() {} 

	Zbior(const Zbior& other); //3.
	Zbior(Zbior&& other) noexcept;
	Zbior& operator=(const Zbior& other);
	Zbior& operator=(Zbior&& other) noexcept;

	operator double() const; //1.

	friend bool operator ==(const Zbior& l, const Zbior& r); //2.
	friend bool operator !=(const Zbior& l, const Zbior& r);

	friend void testKonstruktoraKopiujacego(); //4.

	friend struct KomparatorZbiorow; //5.

	double maksimum() const; //7.
};

struct KomparatorZbiorow {

	bool operator()(const Zbior& l, const Zbior& r) const;
};

