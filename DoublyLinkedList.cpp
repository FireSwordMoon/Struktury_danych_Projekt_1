#include "DoublyLinkedList.hpp"

// Konstruktor - inicjalizuje pusta liste dwukierunkowa
DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

// Destruktor - czysci cala liste z pamieci
DoublyLinkedList::~DoublyLinkedList() {
    while (head != nullptr) {
        pop_front();
    }
}

// Wstawianie na poczatek - aktualizuje wskazniki head i prev
void DoublyLinkedList::push_front(int element) {
    DNode* newNode = new DNode(element);
    if (head == nullptr) {
        head = tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    size++;
}

// Wstawianie na koniec - aktualizuje wskazniki tail i next
void DoublyLinkedList::push_back(int element) {
    DNode* newNode = new DNode(element);
    if (tail == nullptr) {
        head = tail = newNode;
    } else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    size++;
}

// Wstawianie na wybrana pozycje z optymalizacja kierunku szukania
void DoublyLinkedList::push_at(int position, int element) {
    if (position <= 0) {
        push_front(element);
        return;
    }
    if (position >= size) {
        push_back(element);
        return;
    }
    
    DNode* temp;
    // Optymalizacja: szukamy od head lub tail w zaleznosci od tego gdzie blizej
    if (position < size / 2) {
        temp = head;
        for (int i = 0; i < position; i++) temp = temp->next;
    } else {
        temp = tail;
        for (int i = size - 1; i > position; i--) temp = temp->prev;
    }
    
    DNode* newNode = new DNode(element);
    newNode->prev = temp->prev;
    newNode->next = temp;
    
    // Przepiecie wskaznikow sasiadow
    if (temp->prev != nullptr) {
        temp->prev->next = newNode;
    }
    temp->prev = newNode;
    size++;
}

// Usuwanie z poczatku - aktualizuje head i prev nastepnika
void DoublyLinkedList::pop_front() {
    if (head == nullptr) return;
    
    DNode* temp = head;
    head = head->next;
    
    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr; // Lista stala sie pusta
    }
    
    delete temp;
    size--;
}

// Usuwanie z konca - dzieki wskaznikowi tail i prev operacja trwa O(1)
void DoublyLinkedList::pop_back() {
    if (tail == nullptr) return;
    
    DNode* temp = tail;
    tail = tail->prev;
    
    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr; // Lista stala sie pusta
    }
    
    delete temp;
    size--;
}

// Usuwanie z konkretnej pozycji z optymalizacja dojscia do wezla
void DoublyLinkedList::pop_at(int position) {
    if (position < 0 || position >= size || head == nullptr) return;
    
    if (position == 0) {
        pop_front();
        return;
    }
    if (position == size - 1) {
        pop_back();
        return;
    }
    
    DNode* nodeToDelete;
    // Wybor krotszej drogi do elementu
    if (position < size / 2) {
        nodeToDelete = head;
        for (int i = 0; i < position; i++) nodeToDelete = nodeToDelete->next;
    } else {
        nodeToDelete = tail;
        for (int i = size - 1; i > position; i--) nodeToDelete = nodeToDelete->prev;
    }
    
    // Wypiecie wezla poprzez polaczenie jego sasiadow ze soba
    nodeToDelete->prev->next = nodeToDelete->next;
    nodeToDelete->next->prev = nodeToDelete->prev;
    
    delete nodeToDelete;
    size--;
}

// Szuka wszystkich wystapien elementu i wypisuje ich indeksy
void DoublyLinkedList::search(int element) {
    DNode* temp = head;
    int index = 0;
    int count = 0;

    // Iteracja po calej liscie dwukierunkowej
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

bool DoublyLinkedList::search_bool(int element) {
    DNode* temp = head;

    while (temp != nullptr) {
        if (temp->data == element) {
            return true;
        }
        temp = temp->next;
    }

    return false;
}

// Wypisuje stan listy dwukierunkowej: elementy oraz aktualny rozmiar
void DoublyLinkedList::print_list() {
    DNode* temp = head;
    std::cout << "Elements of list: ";
    while (temp != nullptr) {
        std::cout << temp->data << " ";
        temp = temp->next;
    }
    std::cout << std::endl;
    std::cout << "Number of elements in list: " << size << std::endl;
}
