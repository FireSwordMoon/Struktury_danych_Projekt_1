#include "LinkedList.hpp"

// Konstruktor - inicjalizuje pusta liste
LinkedList::LinkedList() : head(nullptr), tail(nullptr), size(0) {}

// Destruktor - usuwa wszystkie wezly i zwalnia pamiec
LinkedList::~LinkedList() {
    while (head != nullptr) {
        pop_front();
    }
}

// Dodawanie elementu na poczatek listy
void LinkedList::push_front(int element) {
    SNode* newNode = new SNode(element);
    if (head == nullptr) {
        // Jesli lista byla pusta nowy wezel jest jednoczesnie poczatkiem i koncem
        head = tail = newNode;
    } else {
        newNode->next = head;
        head = newNode;
    }
    size++;
}

// Dodawanie elementu na koniec listy (wykorzystuje wskaznik tail dla szybkosci O(1))
void LinkedList::push_back(int element) {
    SNode* newNode = new SNode(element);
    if (tail == nullptr) {
        // Przypadek pustej listy
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    size++;
}

// Wstawianie elementu na dowolna pozycje
void LinkedList::push_at(int position, int element) {
    // Walidacja pozycji - skrajne przypadki
    if (position <= 0) {
        push_front(element);
        return;
    }
    if (position >= size) {
        push_back(element);
        return;
    }
    
    SNode* newNode = new SNode(element);
    SNode* temp = head;
    // Iteracja do elementu poprzedzajacego wybrana pozycje
    for (int i = 0; i < position - 1; i++) {
        temp = temp->next;
    }
    
    newNode->next = temp->next;
    temp->next = newNode;
    size++;
}

// Usuwanie elementu z poczatku listy
void LinkedList::pop_front() {
    if (head == nullptr) return;
    
    SNode* temp = head;
    head = head->next;
    delete temp; // Zwolnienie pamieci wezla
    size--;
    
    if (head == nullptr) {
        tail = nullptr; // Lista stala sie pusta
    }
}

// Usuwanie elementu z konca listy (wymaga znalezienia przedostatniego elementu - O(n))
void LinkedList::pop_back() {
    if (head == nullptr) return;
    
    if (head == tail) {
        // Jesli w liscie byl tylko jeden element
        delete head;
        head = tail = nullptr;
    } else {
        SNode* temp = head;
        // Szukamy elementu przedostatniego (ktorego next wskazuje na tail)
        while (temp->next != tail) {
            temp = temp->next;
        }
        delete tail;
        tail = temp;
        tail->next = nullptr;
    }
    size--;
}

// Usuwanie elementu z konkretnej pozycji
void LinkedList::pop_at(int position) {
    if (position < 0 || position >= size || head == nullptr) return;
    
    if (position == 0) {
        pop_front();
        return;
    }
    
    SNode* temp = head;
    // Dojscie do elementu przed tym ktory chcemy usunac
    for (int i = 0; i < position - 1; i++) {
        temp = temp->next;
    }
    
    SNode* nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    
    // Jesli usuwamy ostatni element musimy zaktualizowac tail
    if (nodeToDelete == tail) {
        tail = temp;
    }
    
    delete nodeToDelete;
    size--;
}

// Szuka wszystkich wystapien elementu i wypisuje ich indeksy 
void LinkedList::search(int element) {
    SNode* temp = head;
    int index = 0;
    int count = 0;

    // Przechodzimy przez cala liste aby znalezc wszystkie wystapienia
    while (temp != nullptr) {
        if (temp->data == element) {
            if (count == 0) {
                std::cout << "Number " << element << " was found on index: ";
            }
            std::cout << "[" << index << "] ";
            count++;
        }
        temp = temp->next;
        index++;
    }

    if (count == 0) {
        std::cout << "Number " << element << " was not found";
    }
    std::cout << std::endl;
}

bool LinkedList::search_bool(int element) {
    SNode* temp = head;

    while (temp != nullptr) {
        if (temp->data == element) {
            return true;
        }
        temp = temp->next;
    }

    return false;
}

// Wypisuje stan listy: elementy oraz aktualny rozmiar
void LinkedList::print_list() {
    SNode* temp = head;
    std::cout << "Elements of list: ";
    while (temp != nullptr) {
        std::cout << temp->data << " ";
        temp = temp->next;
    }
    std::cout << std::endl;
    std::cout << "Number of elements in list: " << size << std::endl;
}
