#include <stdio.h>
#include <string.h>

#define MAX 100

char undoStack[MAX][100];
char redoStack[MAX][100];
int undoTop = -1;
int redoTop = -1;

// Push to Undo stack
void pushUndo(char text[]) {
    strcpy(undoStack[++undoTop], text);
}

// Push to Redo stack
void pushRedo(char text[]) {
    strcpy(redoStack[++redoTop], text);
}

// Undo operation
void undo() {
    if (undoTop >= 0) {
        printf("Undo: %s\n", undoStack[undoTop]);
        pushRedo(undoStack[undoTop]);
        undoTop--;
    } else {
        printf("Nothing to undo\n");
    }
}

// Redo operation
void redo() {
    if (redoTop >= 0) {
        printf("Redo: %s\n", redoStack[redoTop]);
        pushUndo(redoStack[redoTop]);
        redoTop--;
    } else {
        printf("Nothing to redo\n");
    }
}

int main() {
    int choice;
    char text[100];

    while (1) {
        printf("\n--- Text Editor Menu ---\n");
        printf("1. Type Text\n");
        printf("2. Undo\n");
        printf("3. Redo\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter text: ");
            fgets(text, 100, stdin);
            text[strcspn(text, "\n")] = 0;

            pushUndo(text);

            // Clear redo stack when new action is done
            redoTop = -1;
        }
        else if (choice == 2) {
            undo();
        }
        else if (choice == 3) {
            redo();
        }
        else {
            break;
        }
    }

    return 0;
}