#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>

#include "DynamicArray.hpp"
#include "LinkedList.hpp"
#include "DoublyLinkedList.hpp"

// Funkcja pomocnicza zapisujaca pojedynczy wynik pomiaru do pliku CSV
void saveToCSV(std::ofstream& file, std::string structure, std::string operation, int n, double avg_time_ms) {
    file << structure << ";" << operation << ";" << n << ";" << avg_time_ms << std::endl;
}

int main() {
    // Otwarcie pliku w ktorym beda zapisane wyniki wszystkich testow
    std::ofstream resultsFile("wyniki.csv");
    if (!resultsFile.is_open()) {
        std::cerr << "Blad pliku" << std::endl;
        return 1;
    }

    // Pierwszy wiersz pliku CSV opisuje znaczenie kolejnych kolumn
    resultsFile << "Struktura;Operacja;Liczba_Elementow;Sredni_Czas_ms" << std::endl;

    // Rozmiary danych dobrane tak aby dobrze wygladaly na wykresie z osia logarytmiczna
    std::vector<int> testSizes = {1000, 2000, 5000, 10000, 20000, 50000, 100000};

    // Liczba powtorzen kazdego testu; wyniki sa potem usredniane.
    const int num_repeats = 50;

    // Glowna petla przechodzaca po wszystkich testowanych rozmiarach struktur
    for (int n : testSizes) {
        std::cout << "Testowanie N = " << n << "..." << std::endl;

        //DYNAMIC ARRAY
        {
            // Zmienne sumujace czasy dla kolejnych operacji na tablicy dynamicznej
            double t_push_back = 0, t_push_front = 0, t_push_at = 0;
            double t_pop_back = 0, t_pop_front = 0, t_pop_at = 0, t_search = 0;

            for (int r = 0; r < num_repeats; ++r) {
                // Dla kazdego powtorzenia tworzymy nowa strukture o rozmiarze n
                DynamicArray da;
                for(int i = 0; i < n; i++) da.push_back(i);

                // Push Back - po pomiarze usuwamy dodany element aby wrocic do rozmiaru n
                auto s = std::chrono::high_resolution_clock::now();
                da.push_back(999);
                auto e = std::chrono::high_resolution_clock::now();
                t_push_back += std::chrono::duration<double, std::milli>(e-s).count();
                da.pop_back();

                // Search - operacja nie zmienia rozmiaru struktury
                s = std::chrono::high_resolution_clock::now();
                volatile bool found = da.search_bool(-1);
                e = std::chrono::high_resolution_clock::now();
                (void)found;
                t_search += std::chrono::duration<double, std::milli>(e-s).count();

                // Push Front - po pomiarze cofamy zmiane przez pop_front
                s = std::chrono::high_resolution_clock::now();
                da.push_front(100);
                e = std::chrono::high_resolution_clock::now();
                t_push_front += std::chrono::duration<double, std::milli>(e-s).count();
                da.pop_front();

                // Push At - po pomiarze usuwamy dodany element z tej samej pozycji
                s = std::chrono::high_resolution_clock::now();
                da.push_at(n/2, 200);
                e = std::chrono::high_resolution_clock::now();
                t_push_at += std::chrono::duration<double, std::milli>(e-s).count();
                da.pop_at(n/2);

                // Pop Front - po pomiarze dodajemy element na poczatek aby przywrocic rozmiar n
                s = std::chrono::high_resolution_clock::now();
                da.pop_front();
                e = std::chrono::high_resolution_clock::now();
                t_pop_front += std::chrono::duration<double, std::milli>(e-s).count();
                da.push_front(100);

                // Pop At - po pomiarze dodajemy element w to samo miejsce aby przywrocic rozmiar n
                s = std::chrono::high_resolution_clock::now();
                da.pop_at(n/2);
                e = std::chrono::high_resolution_clock::now();
                t_pop_at += std::chrono::duration<double, std::milli>(e-s).count();
                da.push_at(n/2, 200);

                // Pop Back - po pomiarze dodajemy element na koniec aby przywrocic rozmiar n
                s = std::chrono::high_resolution_clock::now();
                da.pop_back();
                e = std::chrono::high_resolution_clock::now();
                t_pop_back += std::chrono::duration<double, std::milli>(e-s).count();
                da.push_back(999);
            }

            // Zapis srednich czasow operacji dla tablicy dynamicznej
            saveToCSV(resultsFile, "DynamicArray", "push_back", n, t_push_back / num_repeats);
            saveToCSV(resultsFile, "DynamicArray", "search", n, t_search / num_repeats);
            saveToCSV(resultsFile, "DynamicArray", "push_front", n, t_push_front / num_repeats);
            saveToCSV(resultsFile, "DynamicArray", "push_at_mid", n, t_push_at / num_repeats);
            saveToCSV(resultsFile, "DynamicArray", "pop_front", n, t_pop_front / num_repeats);
            saveToCSV(resultsFile, "DynamicArray", "pop_at_mid", n, t_pop_at / num_repeats);
            saveToCSV(resultsFile, "DynamicArray", "pop_back", n, t_pop_back / num_repeats);
        }

        //LINKED LIST
        {
            // Zmienne sumujace czasy dla kolejnych operacji na liscie jednokierunkowej
            double t_push_back = 0, t_push_front = 0, t_push_at = 0;
            double t_pop_back = 0, t_pop_front = 0, t_pop_at = 0, t_search = 0;

            for (int r = 0; r < num_repeats; ++r) {
                // Dla kazdego powtorzenia tworzymy nowa liste o rozmiarze n
                LinkedList ll;
                for(int i = 0; i < n; i++) ll.push_back(i);

                // Push Back - po pomiarze usuwamy dodany element z konca
                auto s = std::chrono::high_resolution_clock::now();
                ll.push_back(999);
                auto e = std::chrono::high_resolution_clock::now();
                t_push_back += std::chrono::duration<double, std::milli>(e-s).count();
                ll.pop_back();

                // Search - operacja nie zmienia rozmiaru struktury
                s = std::chrono::high_resolution_clock::now();
                volatile bool found = ll.search_bool(-1);
                e = std::chrono::high_resolution_clock::now();
                (void)found;
                t_search += std::chrono::duration<double, std::milli>(e-s).count();

                // Push Front - po pomiarze cofamy zmiane przez pop_front
                s = std::chrono::high_resolution_clock::now();
                ll.push_front(100);
                e = std::chrono::high_resolution_clock::now();
                t_push_front += std::chrono::duration<double, std::milli>(e-s).count();
                ll.pop_front();

                // Push At - po pomiarze usuwamy dodany element z tej samej pozycji
                s = std::chrono::high_resolution_clock::now();
                ll.push_at(n/2, 200);
                e = std::chrono::high_resolution_clock::now();
                t_push_at += std::chrono::duration<double, std::milli>(e-s).count();
                ll.pop_at(n/2);

                // Pop Front - po pomiarze dodajemy element na poczatek
                s = std::chrono::high_resolution_clock::now();
                ll.pop_front();
                e = std::chrono::high_resolution_clock::now();
                t_pop_front += std::chrono::duration<double, std::milli>(e-s).count();
                ll.push_front(100);

                // Pop At - po pomiarze dodajemy element w to samo miejsce
                s = std::chrono::high_resolution_clock::now();
                ll.pop_at(n/2);
                e = std::chrono::high_resolution_clock::now();
                t_pop_at += std::chrono::duration<double, std::milli>(e-s).count();
                ll.push_at(n/2, 200);

                // Pop Back - po pomiarze dodajemy element na koniec
                s = std::chrono::high_resolution_clock::now();
                ll.pop_back();
                e = std::chrono::high_resolution_clock::now();
                t_pop_back += std::chrono::duration<double, std::milli>(e-s).count();
                ll.push_back(999);
            }

            // Zapis srednich czasow operacji dla listy jednokierunkowej
            saveToCSV(resultsFile, "LinkedList", "push_back", n, t_push_back / num_repeats);
            saveToCSV(resultsFile, "LinkedList", "search", n, t_search / num_repeats);
            saveToCSV(resultsFile, "LinkedList", "push_front", n, t_push_front / num_repeats);
            saveToCSV(resultsFile, "LinkedList", "push_at_mid", n, t_push_at / num_repeats);
            saveToCSV(resultsFile, "LinkedList", "pop_front", n, t_pop_front / num_repeats);
            saveToCSV(resultsFile, "LinkedList", "pop_at_mid", n, t_pop_at / num_repeats);
            saveToCSV(resultsFile, "LinkedList", "pop_back", n, t_pop_back / num_repeats);
        }

        //DOUBLY LINKED LIST
        {
            // Zmienne sumujace czasy dla kolejnych operacji na liscie dwukierunkowej
            double t_push_back = 0, t_push_front = 0, t_push_at = 0;
            double t_pop_back = 0, t_pop_front = 0, t_pop_at = 0, t_search = 0;

            for (int r = 0; r < num_repeats; ++r) {
                // Dla kazdego powtorzenia tworzymy nowa liste dwukierunkowa o rozmiarze n
                DoublyLinkedList dll;
                for(int i = 0; i < n; i++) dll.push_back(i);

                // Push Back - po pomiarze usuwamy dodany element z konca
                auto s = std::chrono::high_resolution_clock::now();
                dll.push_back(999);
                auto e = std::chrono::high_resolution_clock::now();
                t_push_back += std::chrono::duration<double, std::milli>(e-s).count();
                dll.pop_back();

                // Search - operacja nie zmienia rozmiaru struktury
                s = std::chrono::high_resolution_clock::now();
                volatile bool found = dll.search_bool(-1);
                e = std::chrono::high_resolution_clock::now();
                (void)found;
                t_search += std::chrono::duration<double, std::milli>(e-s).count();

                // Push Front - po pomiarze cofamy zmiane przez pop_front
                s = std::chrono::high_resolution_clock::now();
                dll.push_front(100);
                e = std::chrono::high_resolution_clock::now();
                t_push_front += std::chrono::duration<double, std::milli>(e-s).count();
                dll.pop_front();

                // Push At - po pomiarze usuwamy dodany element z tej samej pozycji
                s = std::chrono::high_resolution_clock::now();
                dll.push_at(n/2, 200);
                e = std::chrono::high_resolution_clock::now();
                t_push_at += std::chrono::duration<double, std::milli>(e-s).count();
                dll.pop_at(n/2);

                // Pop Front - po pomiarze dodajemy element na poczatek
                s = std::chrono::high_resolution_clock::now();
                dll.pop_front();
                e = std::chrono::high_resolution_clock::now();
                t_pop_front += std::chrono::duration<double, std::milli>(e-s).count();
                dll.push_front(100);

                // Pop At - po pomiarze dodajemy element w to samo miejsce
                s = std::chrono::high_resolution_clock::now();
                dll.pop_at(n/2);
                e = std::chrono::high_resolution_clock::now();
                t_pop_at += std::chrono::duration<double, std::milli>(e-s).count();
                dll.push_at(n/2, 200);

                // Pop Back - po pomiarze dodajemy element na koniec
                s = std::chrono::high_resolution_clock::now();
                dll.pop_back();
                e = std::chrono::high_resolution_clock::now();
                t_pop_back += std::chrono::duration<double, std::milli>(e-s).count();
                dll.push_back(999);
            }

            // Zapis srednich czasow operacji dla listy dwukierunkowej
            saveToCSV(resultsFile, "DoublyLinkedList", "push_back", n, t_push_back / num_repeats);
            saveToCSV(resultsFile, "DoublyLinkedList", "search", n, t_search / num_repeats);
            saveToCSV(resultsFile, "DoublyLinkedList", "push_front", n, t_push_front / num_repeats);
            saveToCSV(resultsFile, "DoublyLinkedList", "push_at_mid", n, t_push_at / num_repeats);
            saveToCSV(resultsFile, "DoublyLinkedList", "pop_front", n, t_pop_front / num_repeats);
            saveToCSV(resultsFile, "DoublyLinkedList", "pop_at_mid", n, t_pop_at / num_repeats);
            saveToCSV(resultsFile, "DoublyLinkedList", "pop_back", n, t_pop_back / num_repeats);
        }
    }

    // Zamkniecie pliku po zakonczeniu wszystkich pomiarow
    resultsFile.close();
    std::cout << "Pomiary gotowe" << std::endl;
    return 0;
}
