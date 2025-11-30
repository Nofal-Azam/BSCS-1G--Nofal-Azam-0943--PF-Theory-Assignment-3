#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **lines;
    int count;
    int capacity;
} Editor;

void *xmalloc(size_t size) {
    void *p = malloc(size);
    if (!p) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    return p;
}

void *xrealloc(void *p, size_t size) {
    void *np = realloc(p, size);
    if (!np) {
        printf("Memory reallocation failed!\n");
        exit(1);
    }
    return np;
}

char *strdup_dynamic(const char *s) {
    char *p = xmalloc(strlen(s) + 1);
    strcpy(p, s);
    return p;
}

void initEditor(Editor *ed) {
    (*ed).count = 0;
    (*ed).capacity = 4;
    (*ed).lines = xmalloc((*ed).capacity * sizeof(char*));
}

void growIfNeeded(Editor *ed) {
    if ((*ed).count >= (*ed).capacity) {
        (*ed).capacity *= 2;
        (*ed).lines = xrealloc((*ed).lines, (*ed).capacity * sizeof(char*));
    }
}

void addLine(Editor *ed, const char *text) {
    growIfNeeded(ed);
    (*ed).lines[(*ed).count] = strdup_dynamic(text);
    (*ed).count++;
}

void insertLine(Editor *ed, int index, const char *text) {
    if (index < 0 || index > (*ed).count) {
        printf("Invalid index!\n");
        return;
    }

    growIfNeeded(ed);

    for (int i = (*ed).count; i > index; i--) {
        (*ed).lines[i] = (*ed).lines[i - 1];
    }

    (*ed).lines[index] = strdup_dynamic(text);
    (*ed).count++;
}

void deleteLine(Editor *ed, int index) {
    if (index < 0 || index >= (*ed).count) {
        printf("Invalid index!\n");
        return;
    }

    free((*ed).lines[index]);

    for (int i = index; i < (*ed).count - 1; i++) {
        (*ed).lines[i] = (*ed).lines[i + 1];
    }

    (*ed).count--;
}

void printLines(Editor *ed) {
    if ((*ed).count == 0) {
        printf("No lines stored.\n");
        return;
    }

    for (int i = 0; i < (*ed).count; i++) {
        printf("%d: %s\n", i, (*ed).lines[i]);
    }
}

void shrinkToFit(Editor *ed) {
    if ((*ed).capacity > (*ed).count) {
        (*ed).capacity = (*ed).count;
        (*ed).lines = xrealloc((*ed).lines, (*ed).capacity * sizeof(char*));
        printf("Memory shrunk to exactly %d lines.\n", (*ed).count);
    } else {
        printf("No extra memory to shrink.\n");
    }
}

void saveToFile(Editor *ed, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Cannot open file for writing!\n");
        return;
    }

    for (int i = 0; i < (*ed).count; i++) {
        fprintf(f, "%s\n", (*ed).lines[i]);
    }

    fclose(f);
    printf("Saved successfully.\n");
}

void loadFromFile(Editor *ed, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Cannot open file for reading!\n");
        return;
    }

    for (int i = 0; i < (*ed).count; i++) {
        free((*ed).lines[i]);
    }
    (*ed).count = 0;

    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), f)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        addLine(ed, buffer);
    }

    fclose(f);
    printf("Loaded successfully.\n");
}

void freeEditor(Editor *ed) {
    for (int i = 0; i < (*ed).count; i++) {
        free((*ed).lines[i]);
    }
    free((*ed).lines);
}


int main() {
    Editor ed;
    initEditor(&ed);

    int choice, index;
    char temp[1024];
    char filename[256];

    while (1) {
        printf("\n   TEXT EDITOR MENU     \n");
        printf("1. Add Line\n");
        printf("2. Insert Line at Index\n");
        printf("3. Delete Line\n");
        printf("4. Print Lines\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Shrink Memory to Fit\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);
        getchar();

        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("Enter line: ");
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                addLine(&ed, temp);
                break;

            case 2:
                printf("Enter index: ");
                scanf("%d", &index);
                getchar();
                printf("Enter line: ");
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                insertLine(&ed, index, temp);
                break;

            case 3:
                printf("Enter index: ");
                scanf("%d", &index);
                getchar();
                deleteLine(&ed, index);
                break;

            case 4:
                printLines(&ed);
                break;

            case 5:
                printf("Enter filename: ");
                scanf("%255s", filename);
                saveToFile(&ed, filename);
                break;

            case 6:
                printf("Enter filename: ");
                scanf("%255s", filename);
                loadFromFile(&ed, filename);
                break;

            case 7:
                shrinkToFit(&ed);
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    freeEditor(&ed);
    return 0;
}