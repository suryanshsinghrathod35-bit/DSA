#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Player {
    int id;
    char name[20];
    int score;
    struct Player* next;
};

struct Player* head = NULL;
struct Player* current_turn = NULL;

void addBegin(int id, char* name) {
    struct Player* newP = (struct Player*)malloc(sizeof(struct Player));
    newP->id = id;
    strcpy(newP->name, name);
    newP->score = 0;
    
    if (head == NULL) {
        head = newP;
        newP->next = head;
        current_turn = head;
    } else {
        struct Player* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        newP->next = head;
        temp->next = newP;
        head = newP;
    }
}

void addEnd(int id, char* name) {
    struct Player* newP = (struct Player*)malloc(sizeof(struct Player));
    newP->id = id;
    strcpy(newP->name, name);
    newP->score = 0;
    
    if (head == NULL) {
        head = newP;
        newP->next = head;
        current_turn = head;
    } else {
        struct Player* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = newP;
        newP->next = head;
    }
}

void addPosition(int id, char* name, int pos) {
    if (pos == 1) {
        addBegin(id, name);
        return;
    }
    
    struct Player* newP = (struct Player*)malloc(sizeof(struct Player));
    newP->id = id;
    strcpy(newP->name, name);
    newP->score = 0;
    
    if (head == NULL) {
        head = newP;
        newP->next = head;
        current_turn = head;
        return;
    }
    
    struct Player* temp = head;
    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;
        if (temp == head) {
            printf("Position out of bounds.\n");
            free(newP);
            return;
        }
    }
    newP->next = temp->next;
    temp->next = newP;
}

void removePlayer(int id) {
    if (head == NULL) {
        printf("No players in the game.\n");
        return;
    }
    
    struct Player *temp = head, *prev = NULL;
    
    if (head->id == id) {
        if (head->next == head) {
            if (current_turn == head) current_turn = NULL;
            free(head);
            head = NULL;
            return;
        }
        struct Player* last = head;
        while (last->next != head) {
            last = last->next;
        }
        if (current_turn == head) current_turn = head->next;
        head = head->next;
        last->next = head;
        free(temp);
        return;
    }
    
    prev = head;
    temp = head->next;
    while (temp != head) {
        if (temp->id == id) {
            if (current_turn == temp) current_turn = temp->next;
            prev->next = temp->next;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Player ID %d not found.\n", id);
}

void searchPlayer(int id) {
    if (head == NULL) {
        printf("No players in the game.\n");
        return;
    }
    struct Player* temp = head;
    do {
        if (temp->id == id) {
            printf("Found Player - ID: %d | Name: %s | Score: %d\n", temp->id, temp->name, temp->score);
            return;
        }
        temp = temp->next;
    } while (temp != head);
    printf("Player ID %d not found.\n", id);
}

void displayPlayers() {
    if (head == NULL) {
        printf("No players to display.\n");
        return;
    }
    struct Player* temp = head;
    printf("Turn Order: ");
    do {
        printf("[%s (ID:%d, Score:%d)] -> ", temp->name, temp->id, temp->score);
        temp = temp->next;
    } while (temp != head);
    printf("(Back to %s)\n", head->name);
}

void nextTurn() {
    if (current_turn == NULL) return;
    
    printf("%s is taking their turn! (+10 points)\n", current_turn->name);
    current_turn->score += 10; 
    current_turn = current_turn->next;
}

void simulateRounds(int rounds) {
    if (head == NULL) {
        printf("No players to simulate rounds.\n");
        return;
    }
    
    printf("\n--- Simulating %d Game Rounds ---\n", rounds);
    
    int playerCount = 0;
    struct Player* temp = head;
    do {
        playerCount++;
        temp = temp->next;
    } while (temp != head);
    
    int totalTurns = rounds * playerCount;
    
    for (int i = 1; i <= totalTurns; i++) {
        nextTurn();
    }
}

int main() {
    addBegin(1, "Mario");
    addEnd(2, "Luigi");
    addEnd(4, "Bowser");
    addPosition(3, "Peach", 3);
    
    printf("Initial Game Setup:\n");
    displayPlayers();
    
    printf("\nSearching for Player 3:\n");
    searchPlayer(3);
    
    printf("\nRemoving Bowser (ID: 4)...\n");
    removePlayer(4);
    displayPlayers();
    
    simulateRounds(2);
    
    printf("\nFinal Scores after 2 rounds:\n");
    displayPlayers();

    return 0;
}