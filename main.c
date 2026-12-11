#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_SIZE 100
#define URL_LENGTH 256

typedef struct { char websites[MAX_SIZE][URL_LENGTH]; int top; } Stack;
typedef struct HistoryNode {
    char website[URL_LENGTH];
    struct HistoryNode *prev, *next;
} HistoryNode;

void initializeStack(Stack *s) { s->top = -1; }
int isEmpty(Stack *s) { return s->top == -1; }
int isFull(Stack *s) { return s->top == MAX_SIZE - 1; }
int push(Stack *s, const char url[]) {
    if (isFull(s)) return 0;
    snprintf(s->websites[++s->top], URL_LENGTH, "%s", url);
    return 1;
}
int pop(Stack *s, char url[]) {
    if (isEmpty(s)) return 0;
    snprintf(url, URL_LENGTH, "%s", s->websites[s->top--]);
    return 1;
}
int websiteExists(HistoryNode *p, const char url[]) {
    while (p) { if (strcmp(p->website, url) == 0) return 1; p = p->next; }
    return 0;
}
int insertHistory(HistoryNode **head, HistoryNode **tail, const char url[]) {
    HistoryNode *n = malloc(sizeof(HistoryNode));
    if (!n) { printf("Memory allocation failed!\n"); return 0; }
    snprintf(n->website, URL_LENGTH, "%s", url);
    n->prev = *tail; n->next = NULL;
    if (*tail) (*tail)->next = n; else *head = n;
    *tail = n;
    return 1;
}
void displayHistory(HistoryNode *p) {
    int i = 1;
    if (!p) { printf("Browsing history is empty.\n"); return; }
    printf("\n--- Complete Browsing History ---\n");
    while (p) { printf("%d. %s\n", i++, p->website); p = p->next; }
}
void clearHistory(HistoryNode **head, HistoryNode **tail) {
    HistoryNode *p = *head;
    while (p) { HistoryNode *tmp = p; p = p->next; free(tmp); }
    *head = *tail = NULL;
}
int main(void) {
    Stack back, forward;
    HistoryNode *head = NULL, *tail = NULL;
    char current[URL_LENGTH] = "", url[URL_LENGTH];
    int choice, ch;
    initializeStack(&back); initializeStack(&forward);
    while (1) {
        printf("\n--- BROWSER HISTORY MANAGEMENT ---\n"
               "1. Visit New Website\n2. View Current Website\n"
               "3. Go Back\n4. Go Forward\n5. View Complete History\n"
               "6. Clear Browsing History\nEnter choice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) { printf("\nInput ended. Closing.\n"); break; }
            printf("Invalid input! Enter a number.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            continue;
        }
        switch (choice) {
        case 1:
            printf("Enter website URL: ");
            if (scanf("%255s", url) != 1) { printf("Unable to read URL.\n"); goto cleanup; }
            if (websiteExists(head, url)) { printf("Website already visited!\n"); break; }
            if (current[0] && isFull(&back)) { printf("Back stack is full!\n"); break; }
            if (!insertHistory(&head, &tail, url)) break;
            if (current[0]) push(&back, current);
            snprintf(current, URL_LENGTH, "%s", url);
            initializeStack(&forward);
            printf("Website visited successfully!\n");
            break;
        case 2:
            if (!current[0]) printf("No website is currently open.\n");
            else printf("Current website: %s\n", current);
            break;
        case 3:
            if (isEmpty(&back)) printf("No previous website available!\n");
            else if (push(&forward, current)) { pop(&back, current); printf("Moved back.\n"); }
            else printf("Forward stack is full!\n");
            break;
        case 4:
            if (isEmpty(&forward)) printf("No forward website available!\n");
            else if (push(&back, current)) { pop(&forward, current); printf("Moved forward.\n"); }
            else printf("Back stack is full!\n");
            break;
        case 5: displayHistory(head); break;
        case 6:
            clearHistory(&head, &tail);
            initializeStack(&back); initializeStack(&forward); current[0] = '\0';
            printf("Browsing history cleared!\n");
            break;
        default: printf("Invalid choice! Enter 1 to 6.\n");
        }
    }
cleanup:
    clearHistory(&head, &tail);
    return 0;
}
