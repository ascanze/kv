#include <stdio.h>
#include <string.h>
#define MAX_ENTRIES 100

struct entry {
    char key[64];
    char value[128];
};

int find_entry(struct entry entries[], int count, const char *key) {
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].key, key) == 0){
            return i;
        }
    }
    return -1;
}

int load_entries(struct entry entries[], const char *filename){
    FILE *f = fopen(filename, "r");
    if (f == NULL){
        printf("Could not load\n");
        return 0;
    }
    char line[256];
    char key[64], value[128];
    int count = 0;
    printf("Loading data...\n");
    while (1)
    {
        if (!fgets(line, sizeof line, f)) break;

        int n = sscanf(line, "%63s %127s", key, value);
        if (n == 2){
            strcpy(entries[count].key, key);
            strcpy(entries[count].value, value);
            
            printf("Key = %s and value = %s\n", key, value);
            count++;
        }

        if (count == MAX_ENTRIES){
            printf("Store full!\n");
            break;
        }
    }
    fclose(f);
    printf("Data loaded!\n");
    return count;
}

void save_entries(struct entry entries[], int count, const char *filename) {
    FILE *f = fopen(filename, "w");   // "w" replaces the old contents
    if (f == NULL) {
        printf("Could not save\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(f, "%s %s\n", entries[i].key, entries[i].value);
    }

    fclose(f);
}

int main(void) {
    char line[256];
    struct entry entries[MAX_ENTRIES];
    int count = load_entries(entries, "data.txt");   // how many are in use

    while (1) {
        printf("> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;
        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "quit") == 0) break;
        char cmd[16], key[64], value[128];
        int n = sscanf(line, "%15s %63s %127s", cmd, key, value);

        if (n == 3 && strcmp(cmd, "set") == 0) {
            int found = find_entry(entries, count, key);

            if (found != -1) {
                strcpy(entries[found].key, key);
                strcpy(entries[found].value, value);
                printf("key updated\n");
            } else if (count == MAX_ENTRIES) {
                printf("Store full\n");
            } else {
                strcpy(entries[count].key, key);
                strcpy(entries[count].value, value);
                count++;
                printf("key = %s, value = %s\n", key, value);
            }
            
        } else if (n == 2 && strcmp(cmd, "get") == 0) {
            printf("getting %s\n", key);
            int found = find_entry(entries, count, key);

            if (found == -1){
                printf("Key not found!\n");
            } else {
                printf("Value: %s\n", entries[found].value);
            }
        } else if (n == 2 && strcmp(cmd, "delete") == 0) {
            printf("deleting %s\n", key);
            int found = find_entry(entries, count, key);
            if (found != -1){
                entries[found] = entries[count - 1];
                count--;
                printf("Key deleted!\n");
            } else {
                printf("Key not found!\n");
            }
        } else {
            printf("Unknown command\n");
        }
    }

    save_entries(entries, count, "data.txt");

    return 0;
}