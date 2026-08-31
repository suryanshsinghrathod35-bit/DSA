#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Song {
    int song_id;
    char song_name[50];
    char artist_name[50];
    float duration;
    struct Song* prev;
    struct Song* next;
};

struct Song* head = NULL;
struct Song* current = NULL;

void addSongAtEnd(int id, const char* name, const char* artist, float duration) {
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    newSong->song_id = id;
    strcpy(newSong->song_name, name);
    strcpy(newSong->artist_name, artist);
    newSong->duration = duration;
    newSong->next = NULL;

    if (head == NULL) {
        newSong->prev = NULL;
        head = newSong;
        current = head;
    } else {
        struct Song* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newSong;
        newSong->prev = temp;
    }
}

void removeSong(int id) {
    struct Song* temp = head;
    while (temp != NULL && temp->song_id != id) {
        temp = temp->next;
    }
    if (temp == NULL) return;
    if (temp->prev != NULL) temp->prev->next = temp->next;
    else head = temp->next;
    if (temp->next != NULL) temp->next->prev = temp->prev;
    if (current == temp) current = temp->next ? temp->next : temp->prev;
    free(temp);
}

void playNext() {
    if (current != NULL && current->next != NULL) {
        current = current->next;
        printf("Playing next: %s\n", current->song_name);
    } else {
        printf("End of playlist.\n");
    }
}

void playPrevious() {
    if (current != NULL && current->prev != NULL) {
        current = current->prev;
        printf("Playing previous: %s\n", current->song_name);
    } else {
        printf("Beginning of playlist.\n");
    }
}

void displayForward() {
    struct Song* temp = head;
    printf("\nPlaylist (Forward):\n");
    while (temp != NULL) {
        printf("%d: %s by %s\n", temp->song_id, temp->song_name, temp->artist_name);
        temp = temp->next;
    }
}

void displayReverse() {
    if (head == NULL) return;
    struct Song* temp = head;
    while (temp->next != NULL) temp = temp->next;
    printf("\nPlaylist (Reverse):\n");
    while (temp != NULL) {
        printf("%d: %s by %s\n", temp->song_id, temp->song_name, temp->artist_name);
        temp = temp->prev;
    }
}

int main() {
    addSongAtEnd(1, "Faded", "Alan Walker", 5.55);
    addSongAtEnd(2, "Shape of You", "Ed Sheeran", 6.30);
    addSongAtEnd(3, "Let me Love You", "Justin Beiber", 3.03);
    
    displayForward();
    playNext();
    playPrevious();
    removeSong(2);
    displayReverse();
    
    return 0;
}