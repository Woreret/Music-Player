#include <iostream>
#include "Song.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

int main() {
    system("chcp 65001 > nul");

    std::cout << "=== Музичний Плеєр ===\n";

    Song s1("Bohemian Rhapsody", "Queen", 354);
    Song s2("Hotel California", "Eagles", 390);
    Song s3("Imagine", "John Lennon", 183);

    std::cout << "\n[Історія відтворення] (Однозв'язний список):\n";
    SinglyLinkedList<Song> history;
    
    history.push_back(s1);
    history.push_back(s2);
    history.insert(1, s3);  
    history.print();
    
    std::cout << "Кількість пісень: " << history.size() << "\n";
    std::cout << "Індекс пісні 'Imagine': " << history.find(s3) << "\n";

    std::cout << "\n----------------------------------------\n";
    std::cout << "\n[Плейлист] (Двозв'язний список):\n";
    DoublyLinkedList<Song> playlist;
    
    playlist.push_back(s1);
    playlist.push_front(s2);
    playlist.print();
    
    std::cout << "\nПісля видалення першої пісні:\n";
    playlist.pop_front();
    playlist.print();

    std::cout << "Пісня за індексом 0: " << playlist[0] << "\n";

    return 0;
}
