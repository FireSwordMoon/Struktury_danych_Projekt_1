#pragma once
#include <iostream>

// Struktura wezla dla listy dwukierunkowej
struct DNode {
    int data;           // Przechowywana wartosc calkowita
    DNode* next;        // Wskaznik na nastepny element w liscie
    DNode* prev;        // Wskaznik na poprzedni element w liscie
    DNode(int val) : data(val), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
private:
    DNode* head;        // Wskaznik na pierwszy element listy
    DNode* tail;        // Wskaznik na ostatni element listy
    int size;           // Aktualna liczba elementow w liscie

public:
    // Konstruktor i Destruktor
    DoublyLinkedList(); // Inicjalizuje pusta liste dwukierunkowa
    ~DoublyLinkedList();// Czysci pamiec zajeta przez wszystkie wezly

    // Metody dodajace elementy
    void push_front(int element);            // Wstawia element na poczatek listy
    void push_back(int element);             // Dodaje element na koniec listy
    void push_at(int position, int element); // Wstawia element na konkretna pozycje

    // Metody usuwajace elementy
    void pop_front();        // Usuwa pierwszy element z listy
    void pop_back();         // Usuwa ostatni element z listy
    void pop_at(int position); // Usuwa element z konkretnej pozycji

    // Metody narzedziowe
    void search(int element); // Szuka wszystkich wystapien i wypisuje ich indeksy
    bool search_bool(int element); // Sprawdza czy element istnieje bez wypisywania
    void print_list();        // Wypisuje zawartosc i aktualny rozmiar listy
};
