#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char song[50];
    struct Node *prev, *next;
};

struct Node *head = NULL, *current = NULL;

void addSong(char name[]) {
    struct Node *newNode = malloc(sizeof(struct Node));
    strcpy(newNode->song, name);

    if (head == NULL) {
        head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
    } else {
        struct Node *last = head->prev;

        newNode->next = head;
        newNode->prev = last;
        last->next = newNode;
        head->prev = newNode;
    }

    if (current == NULL)
        current = head;

    printf("Song added successfully!\n");
}

void playSong() {
    if (current == NULL) {
        printf("Playlist is empty!\n");
        return;
    }

    printf("Now Playing: %s\n", current->song);
}

void nextSong() {
    if (current == NULL) {
        printf("Playlist is empty!\n");
        return;
    }

    current = current->next;
    playSong();
}

void previousSong() {
    if (current == NULL) {
        printf("Playlist is empty!\n");
        return;
    }

    current = current->prev;
    playSong();
}

int main() {
    int choice;
    char name[50];

    do {
        printf("\n--- MUSIC PLAYLIST ---\n");
        printf("1. Add Song\n");
        printf("2. Play Current Song\n");
        printf("3. Next Song\n");
        printf("4. Previous Song\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter song name: ");
                scanf(" %49[^\n]", name);
                addSong(name);
                break;

            case 2:
                playSong();
                break;

            case 3:
                nextSong();
                break;

            case 4:
                previousSong();
                break;

            case 5:
                printf("Exiting playlist...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}
