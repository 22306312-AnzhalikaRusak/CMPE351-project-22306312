#include "cmpe351.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct Process {
    int id;
    int burst;
    int priority;
    int arrival;
    int remaining;
    int waiting;
    int complete;
    struct Process *next;

} Process;

Process *create_process (int id, int burst, int arrival, int priority)
{
    Process *p = malloc(sizeof(Process));
    if (p==NULL)
{
    printf( "Memory allocation error\n");
    exit(1);

}
p->id = id;
p->burst = burst;
p->priority = priority;
p->arrival = arrival;
p->remaining = burst;
p->waiting = 0;
p->complete = 0;
p->next=NULL;
return p;

}
void append_process(Process **head, int id, int burst, int arrival, int priority)
{
    Process *p = create_process (id, burst, arrival, priority);
    if (*head==NULL){
        *head= p;
        return;
    }
    Process *current= *head;
    while (current->next!=NULL) {
current = current ->next;
    }
    current->next=p;
}


Process *read_input (const char *filename, int *count)
{
    FILE *file=fopen(filename, "r");
    if (file==NULL){
        printf ("The input file can't be opened\n");
        return NULL;
    }
    Process *head=NULL;
    int burst;
    int priority;
    int arrival;
    int id=1;
    while (fscanf(file, "%d:%d:%d", &burst, &arrival, &priority) == 3)
    {
        if (burst<=0||arrival<0) {
            printf("Invalid data\n");
            fclose(file);
            return NULL;
        }
        append_process(&head, id, burst, arrival, priority);
        id++;

    }
    fclose(file);
    *count=id-1;
    if (*count==0){
        printf("Input file is empty\n");
        return NULL;
    }
return head;
}