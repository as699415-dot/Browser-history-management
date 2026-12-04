#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define URL_LENGTH 256

/* Stack: stores websites for Back and Forward navigation. */
typedef struct
{
    char websites[MAX_SIZE][URL_LENGTH];
    int top;
} Stack;

/* Doubly Linked List: stores the complete browsing history. */
typedef struct HistoryNode
{
    char website[URL_LENGTH];
    struct HistoryNode *prev;
    struct HistoryNode *next;
} HistoryNode;

/* ---------- STACK FUNCTIONS ---------- */

void initializeStack(Stack *s)
{
    s->top = -1;
}

int isEmpty(Stack *s)
{
    return s->top == -1;
}

int isFull(Stack *s)
{
    return s->top == MAX_SIZE - 1;
}

int push(Stack *s, const char website[])
{
    if (isFull(s))
        return 0;

    s->top++;
    snprintf(s->websites[s->top], URL_LENGTH, "%s", website);
    return 1;
}

int pop(Stack *s, char website[])
{
    if (isEmpty(s))
        return 0;

    snprintf(website, URL_LENGTH, "%s", s->websites[s->top]);
    s->top--;
    return 1;
}

/* ---------- DOUBLY LINKED LIST FUNCTIONS ---------- */

int insertHistory(HistoryNode **head, HistoryNode **tail, const char website[])
{
    HistoryNode *newNode = malloc(sizeof(HistoryNode));

    if (newNode == NULL)
    {
        printf("Unable to add website: memory allocation failed.\n");
        return 0;
    }

    snprintf(newNode->website, URL_LENGTH, "%s", website);
    newNode->prev = *tail;
    newNode->next = NULL;

    if (*head == NULL)
        *head = newNode;
    else
        (*tail)->next = newNode;

    *tail = newNode;
    return 1;
}

void displayHistory(HistoryNode *head)
{
    int count = 1;

    if (head == NULL)
    {
        printf("\nBrowsing history is empty.\n");
        return;
    }

    printf("\n========== COMPLETE BROWSING HISTORY ==========\n");

    while (head != NULL)
    {
        printf("%d. %s\n", count++, head->website);
        head = head->next;
    }
}

void clearHistory(HistoryNode **head, HistoryNode **tail)
{
    HistoryNode *current = *head;

    while (current != NULL)
    {
        HistoryNode *temp = current;
        current = current->next;
        free(temp);
    }

    *head = NULL;
    *tail = NULL;
}

/* ---------- MAIN PROGRAM ---------- */

int main(void)
{
    Stack backStack, forwardStack;
    HistoryNode *head = NULL, *tail = NULL;
    char currentWebsite[URL_LENGTH] = "";
    char website[URL_LENGTH];
    int choice;

    initializeStack(&backStack);
    initializeStack(&forwardStack);

    while (1)
    {
        printf("\n====================================\n");
        printf("   BROWSER HISTORY MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Visit New Website\n");
        printf("2. View Current Website\n");
        printf("3. Go Back\n");
        printf("4. Go Forward\n");
        printf("5. View Complete History\n");
        printf("6. Clear Browsing History\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;

            if (feof(stdin))
            {
                printf("\nInput ended. Closing the program.\n");
                break;
            }

            printf("Invalid input! Please enter a number from 1 to 6.\n");
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            continue;
        }

        switch (choice)
        {
            case 1:
                printf("Enter website URL: ");

                if (scanf("%255s", website) != 1)
                {
                    printf("\nUnable to read website URL.\n");
                    clearHistory(&head, &tail);
                    return 0;
                }

                /* Do not change navigation if the Back Stack is full. */
                if (currentWebsite[0] != '\0' && isFull(&backStack))
                {
                    printf("Cannot visit a new website: Back stack is full.\n");
                    break;
                }

                /* Save the visit in the complete history first. */
                if (!insertHistory(&head, &tail, website))
                    break;

                if (currentWebsite[0] != '\0')
                    push(&backStack, currentWebsite);

                snprintf(currentWebsite, URL_LENGTH, "%s", website);
                initializeStack(&forwardStack);
                printf("Website visited successfully!\n");
                break;

            case 2:
                if (currentWebsite[0] == '\0')
                    printf("No website is currently open.\n");
                else
                    printf("Current website: %s\n", currentWebsite);
                break;

            case 3:
                if (isEmpty(&backStack))
                {
                    printf("No previous website available!\n");
                }
                else if (push(&forwardStack, currentWebsite))
                {
                    pop(&backStack, currentWebsite);
                    printf("Moved back successfully!\n");
                }
                else
                {
                    printf("Cannot go back: Forward stack is full.\n");
                }
                break;

            case 4:
                if (isEmpty(&forwardStack))
                {
                    printf("No forward website available!\n");
                }
                else if (push(&backStack, currentWebsite))
                {
                    pop(&forwardStack, currentWebsite);
                    printf("Moved forward successfully!\n");
                }
                else
                {
                    printf("Cannot go forward: Back stack is full.\n");
                }
                break;

            case 5:
                displayHistory(head);
                break;

            case 6:
                clearHistory(&head, &tail);
                initializeStack(&backStack);
                initializeStack(&forwardStack);
                currentWebsite[0] = '\0';
                printf("Browsing history cleared successfully!\n");
                break;

            default:
                printf("Invalid choice! Please enter a number from 1 to 6.\n");
        }
    }

    clearHistory(&head, &tail);
    return 0;
}
