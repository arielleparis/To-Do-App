#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LEN 128

typedef struct {
char description[MAX_LEN];
int done;
} Task;

static void strip_newline(char *str) {
size_t len = strlen(str);
if (len > 0 && str[len - 1] == '\n') {
str[len - 1] = '\0';
}
}

static void clear_input_buffer(void) {
int ch;
while ((ch = getchar()) != '\n' && ch != EOF) {
/* discard extra input */
}
}

static void add_task(Task tasks[], int *count) {
if (*count >= MAX_TASKS) {
printf("Task list is full (max %d).\n", MAX_TASKS);
return;
}

printf("Enter task description: ");
if (fgets(tasks[*count].description, MAX_LEN, stdin) == NULL) {
printf("Failed to read task.\n");
return;
}
strip_newline(tasks[*count].description);

if (tasks[*count].description[0] == '\0') {
printf("Task cannot be empty.\n");
return;
}

tasks[*count].done = 0;
(*count)++;
printf("Task added.\n");
}

static void list_tasks(const Task tasks[], int count) {
if (count == 0) {
printf("No tasks yet.\n");
return;
}

printf("\n--- Your To-Do List ---\n");
for (int i = 0; i < count; i++) {
printf("%d. [%c] %s\n", i + 1, tasks[i].done ? 'x' : ' ', tasks[i].description);
}
}

static void mark_done(Task tasks[], int count) {
if (count == 0) {
printf("No tasks to mark done.\n");
return;
}

list_tasks(tasks, count);
printf("Enter task number to toggle done: ");

int num;
if (scanf("%d", &num) != 1) {
printf("Invalid number.\n");
clear_input_buffer();
return;
}
clear_input_buffer();

if (num < 1 || num > count) {
printf("Task number out of range.\n");
return;
}

tasks[num - 1].done = !tasks[num - 1].done;
printf("Updated task %d.\n", num);
}

static void delete_task(Task tasks[], int *count) {
if (*count == 0) {
printf("No tasks to delete.\n");
return;
}

list_tasks(tasks, *count);
printf("Enter task number to delete: ");

int num;
if (scanf("%d", &num) != 1) {
printf("Invalid number.\n");
clear_input_buffer();
return;
}
clear_input_buffer();

if (num < 1 || num > *count) {
printf("Task number out of range.\n");
return;
}

for (int i = num - 1; i < *count - 1; i++) {
tasks[i] = tasks[i + 1];
}
(*count)--;
printf("Deleted task %d.\n", num);
}

int main(void) {
Task tasks[MAX_TASKS];
int count = 0;
int choice;

while (1) {
printf("\n1. Add task\n2. View tasks\n3. Toggle done\n4. Delete task\n5. Exit\nChoose: ");
if (scanf("%d", &choice) != 1) {
printf("Please enter a number 1-5.\n");
clear_input_buffer();
continue;
}
clear_input_buffer();

switch (choice) {
case 1:
add_task(tasks, &count);
break;
case 2:
list_tasks(tasks, count);
break;
case 3:
mark_done(tasks, count);
break;
case 4:
delete_task(tasks, &count);
break;
case 5:
printf("Goodbye!\n");
return 0;
default:
printf("Invalid choice.\n");
}
}
}
