#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    char title[64];
    float price;
    int pages;
    char language[16];
    int weight;
    int year;
    struct Book *next;
};

struct Book *createBook(const char *title, float price, int pages, const char *language, int weight, int year) {
    struct Book *book = (struct Book *)malloc(sizeof(struct Book));
    strcpy(book->title, title);
    book->price = price;
    book->pages = pages;
    strcpy(book->language, language);
    book->weight = weight;
    book->year = year;
    book->next = NULL;
    return book;
}

void appendBook(struct Book **head, struct Book *newBook) {
    if (*head == NULL) {
        *head = newBook;
        return;
    }
    struct Book *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newBook;
}

void printBooks(struct Book *head) {
    int number = 1;
    struct Book *current = head;
    printf("%-3s %-24s %-8s %-6s %-9s %-7s %s\n", "#", "Title", "Price", "Pages", "Language", "Weight", "Year");
    while (current != NULL) {
        printf("%-3d %-24s %-8.2f %-6d %-9s %-7d %d\n", number, current->title, current->price, current->pages, current->language, current->weight, current->year);
        current = current->next;
        number++;
    }
}

void freeBooks(struct Book *head) {
    struct Book *current = head;
    while (current != NULL) {
        struct Book *next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    struct Book *head = NULL;

    appendBook(&head, createBook("Philosopher's Stone", 350.00, 223, "English", 340, 1997));
    appendBook(&head, createBook("Chamber of Secrets", 370.00, 251, "English", 370, 1998));
    appendBook(&head, createBook("Prisoner of Azkaban", 390.00, 317, "English", 450, 1999));
    appendBook(&head, createBook("Goblet of Fire", 450.00, 636, "English", 840, 2000));
    appendBook(&head, createBook("Order of the Phoenix", 480.00, 766, "English", 990, 2003));
    appendBook(&head, createBook("Half-Blood Prince", 460.00, 607, "English", 800, 2005));
    appendBook(&head, createBook("Deathly Hallows", 470.00, 607, "English", 810, 2007));

    printf("Harry Potter book series\n\n");
    printBooks(head);

    freeBooks(head);
    return 0;
}
