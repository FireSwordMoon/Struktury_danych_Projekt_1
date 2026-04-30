#include <iostream>
#include "DynamicArray.hpp"

// Konstruktor - inicjalizuje tablice z bazowa pojemnoscia 2
DynamicArray::DynamicArray() : size(0), capacity(2) 
{
    arr = new int[capacity];
}

// Destruktor - zwalnia pamiec zajeta przez tablice przy usuwaniu obiektu
DynamicArray::~DynamicArray() 
{
    delete[] arr;
}

// Metoda pomocnicza zwiekszajaca pojemnosc tablicy dwukrotnie
void DynamicArray::size_inc() 
{
    capacity = 2 * capacity;
    int* temp = new int[capacity]; 

    // Przepisanie starych elementow do nowej wiekszej pamieci
    for (int i = 0; i < size; i++) {
        temp[i] = arr[i];
    }

    delete[] arr; // Usuniecie starej tablicy
    arr = temp;   // Podpiecie nowego wskaznika
}

// Metoda pomocnicza zmniejszajaca pojemnosc tablicy o polowe
void DynamicArray::size_dec() 
{
    capacity = capacity / 2;
    int* temp = new int[capacity]; 
                
    // Przepisanie elementow do mniejszej tablicy
    for (int i = 0; i < size; i++) 
    {
        temp[i] = arr[i];
    }

    delete[] arr; // Usuniecie starej tablicy
    arr = temp;   // Podpiecie nowego wskaznika
}

// Wstawianie elementu na sam poczatek tablicy (wymaga przesuniecia wszystkich w prawo)
void DynamicArray::push_front(int element) 
{
    if (size == capacity) { 
        size_inc();
    }

    // Przesuniecie elementow o jeden indeks w prawo
    for (int i = size; i > 0; i--) {
        arr[i] = arr[i - 1];
    }

    arr[0] = element; // Wstawienie na poczatek
    size++;
}

// Dodawanie elementu na koniec tablicy
void DynamicArray::push_back(int element)
{
    if (size == capacity)
    {
        size_inc();
    }
    
    arr[size++] = element; // Wstawienie i inkrementacja rozmiaru
}

// Wstawianie elementu na dowolna poprawna pozycje
void DynamicArray::push_at(int position, int element)
{
    if (size == capacity)
    {
        size_inc();
    }
    
    // Walidacja czy pozycja miesci sie w zakresie tablicy
    if (position >= 0 && position <= size)
    {
        // Przesuniecie elementow od danej pozycji w prawo
        for (int i = size; i > position; i--) {
            arr[i] = arr[i - 1];
        }
    
        arr[position] = element;
        size++;
    }
    else
    {
       std::cout << "Index beyond array range" << std::endl; 
    }
}

// Usuwanie pierwszego elementu (wymaga przesuniecia wszystkich w lewo)
void DynamicArray::pop_front()
{
    if (size > 0)
    {
        // Przesuniecie wszystkich elementow o jeden indeks w lewo
        for (int i = 0; i < size - 1; i++)
        {
            arr[i] = arr[i + 1];
        }
        
        size--;
    }
    
    // Zmniejszenie fizycznego rozmiaru jesli wykorzystanie spadlo ponizej 25%
    if (size > 0 && size <= capacity / 4)
    {
        size_dec();
    }
}

// Usuwanie ostatniego elementu tablicy
void DynamicArray::pop_back()
{
    if (size > 0)
    {
        size--; // Wystarczy zmniejszyc licznik logiczny
    }

    // Sprawdzenie warunku kurczenia tablicy
    if (size > 0 && size <= capacity / 4)
    {
        size_dec();
    }
}

// Usuwanie elementu z konkretnej pozycji
void DynamicArray::pop_at(int position)
{
    // Walidacja zakresu i sprawdzenie czy tablica nie jest pusta
    if (size > 0 && position < size && position >= 0) 
    {
        // Przesuniecie elementow w lewo aby "przykryc" usunieta wartosc
        for (int i = position; i < size - 1; i++)
        {
            arr[i] = arr[i + 1];
        }
        
        size--;
    }
    
    // Sprawdzenie warunku kurczenia tablicy
    if (size > 0 && size <= capacity / 4)
    {
        size_dec();
    }
}

// Wypisuje stan tablicy: elementy aktualny rozmiar oraz calkowita pojemnosc
void DynamicArray::print_array() 
{
    std::cout << "Elements of array : ";
    for (int i = 0; i < size; i++) 
    {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "Number of elements in array: " << size << std::endl;
    std::cout << "Capacity of array: " << capacity << std::endl;
}

// Szuka wszystkich wystapien danego elementu i wypisuje ich indeksy
void DynamicArray::search(int element) 
{
    // Tymczasowa tablica na indeksy znalezionych elementow
    int *tab = new int[size];
    int count = 0;

    for (int i = 0; i < size; i++)
    {   
        if (arr[i] == element)
        {
            tab[count] = i;
            count++;    
        }  
    }
    
    if (count == 0)
    {
        std::cout << "Number " << element << " was not found" << std::endl;
    }
    else
    {
        std::cout << "Number " << element << " was found on index: ";
        for (int i = 0; i < count; i++)
        {
            std::cout << "[" << tab[i] << "] ";
        }
        std::cout << std::endl;
    }

    delete[] tab; // Sprzatanie tymczasowej tablicy indeksow
}

bool DynamicArray::search_bool(int element)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == element)
        {
            return true;
        }
    }

    return false;
}
