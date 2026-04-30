#pragma once
#include <iostream>

// Struktura wezla dla listy jednokierunkowej
struct SNode {
    int data;           // Przechowywana wartosc calkowita
    SNode* next;        // Wskaznik na nastepny element w liscie
    SNode(int val) : data(val), next(nullptr) {}
};

class LinkedList {
private:
    SNode* head;        // Wskaznik na pierwszy element listy (poczatek)
    SNode* tail;        // Wskaznik na ostatni element listy (koniec)
    int size;           // Aktualna liczba elementow w liscie

public:
    // Konstruktor i Destruktor
    LinkedList();       // Inicjalizuje pusta liste
    ~LinkedList();      // Czysci pamiec zajeta przez wszystkie wezly

    // Metody dodajace elementy
    void push_front(int element);            // Wstawia element na sam poczatek listy
    void push_back(int element);             // Dodaje element na koniec listy
    void push_at(int position, int element); // Wstawia element na wskazana pozycje

    // Metody usuwajace elementy
    void pop_front();        // Usuwa pierwszy element z listy
    void pop_back();         // Usuwa ostatni element z listy
    void pop_at(int position); // Usuwa element z konkretnej pozycji
    
    // Metody narzedziowe
    void search(int element); // Szuka wszystkich wystapien i wypisuje ich indeksy
    bool search_bool(int element); // Sprawdza czy element istnieje bez wypisywania
    void print_list();        // Wypisuje zawartosc i aktualny rozmiar listy
};
