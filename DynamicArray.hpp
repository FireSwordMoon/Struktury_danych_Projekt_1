#pragma once

class DynamicArray
{
private:
    int* arr;        // Wskaznik na dynamicznie alokowana tablice w pamieci RAM
    int size;        // Aktualna liczba elementow przechowywanych w tablicy
    int capacity;    // Calkowita pojemnosc (rozmiar fizyczny) tablicy

    // Metody pomocnicze do zarzadzania pamiecia (ukryte przed uzytkownikiem)
    void size_inc(); // Zwieksza pojemnosc dwukrotnie gdy brakuje miejsca
    void size_dec(); // Zmniejsza pojemnosc o polowe gdy zuzycie jest niskie

public:
    // Konstruktor i Destruktor
    DynamicArray();  // Inicjalizuje tablice i rezerwuje poczatkowa pamiec
    ~DynamicArray(); // Zwalnia pamiec przy niszczeniu obiektu

    // Metody dodajace elementy
    void push_back(int element);             // Dodaje element na koniec
    void push_at(int position, int element); // Wstawia element na konkretna pozycje
    void push_front(int element);            // Dodaje element na poczatek

    // Metody usuwajace elementy
    void pop_back();         // Usuwa ostatni element
    void pop_at(int position); // Usuwa element z konkretnej pozycji
    void pop_front();        // Usuwa pierwszy element
    
    // Metody narzedziowe
    void print_array();      // Wypisuje zawartosc i statystyki tablicy
    void search(int element); // Szuka wszystkich wystapien i wypisuje ich indeksy
    bool search_bool(int element); // Sprawdza czy element istnieje bez wypisywania
};
