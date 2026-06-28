#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 5

typedef enum{
  TRUE = 1,
  FALSE = 0
}Bool;

typedef struct Student{
  char studentId[10];
  char name[20];
}student;

typedef struct Node{
  student data;
  struct Node*next;
}Node;

typedef struct{
  struct Node*head;
}Reg_list;

typedef struct waitQueue{
  struct Node*front;
  struct Node*rear;
}waitQueue;

typedef struct stack{
  struct Node*top;
}stack;

/* Function prototypes */
void initList(Reg_list*l);
void initQueue(waitQueue*q);
void initStack(stack*s);
Bool isEmptyQ(waitQueue*q);
void enqueue(waitQueue*q,student S);
student dequeue(waitQueue*q);
void displayQueue(waitQueue*q);
Bool isEmptyStk(stack*s);
void push(student S,stack*s);
student pop(stack*s);
void RegStudent(Reg_list*l,waitQueue*q);
void remove_student(Reg_list*l,waitQueue*q,stack*s);
void UndoLastDrop(Reg_list*l,waitQueue*q,stack*s);
void searchStudent(Reg_list*l);
void displayReg(Reg_list*l);
void displayDropHistory(stack*s);

int reg_count = 0;

void initList(Reg_list*l){
  l->head = NULL;
}

void initQueue(waitQueue*q){
  q->front = NULL;
  q->rear = NULL;
}

void initStack(stack*s){
  s->top = NULL;
}

/* ---------------- Queue Operations ---------------- */
Bool isEmptyQ(waitQueue*q){
  return q->front == NULL;
}

void enqueue(waitQueue*q,student S){
  Node*newnode = (Node*)malloc(sizeof(Node));

  newnode->data = S;
  newnode->next = NULL;

  if(q->rear == NULL){
    q->rear = q->front = newnode;
  }else{
    q->rear->next = newnode;
    q->rear = newnode;
  }

  printf("Student %s, id %s added to the waiting queue.\n",S.name,S.studentId);
}

student dequeue(waitQueue*q){
  student empty = {"", ""};

  if(isEmptyQ(q)){
    printf("Can't delete. Queue is empty.\n");
    return empty;
  }

  student S = q->front->data;
  Node*temp = q->front;

  q->front = q->front->next;

  if(q->front == NULL)
    q->rear = NULL;

  free(temp);

  return S;
}

/* Display waiting Queue */
void displayQueue(waitQueue*q){
  if(isEmptyQ(q)){
    printf("\n Waiting queue is Empty. \n");
    return;
  }

  printf("\n ---Waiting Queue---\n");
  Node*temp = q->front;
  int index = 1;

  while(temp != NULL){
    printf("%d. ID:%s ... Name:%s \n",index++,temp->data.studentId,temp->data.name);
    temp = temp->next;
  }
}

/* ---------------- Stack Operations ---------------- */
Bool isEmptyStk(stack*s){
  return s->top == NULL;
}

void push(student S,stack*s){
  Node*newnode = (Node*)malloc(sizeof(Node));

  newnode->data = S;
  newnode->next = s->top;
  s->top = newnode;
}

student pop(stack*s){
  student empty = {"", ""};

  if(isEmptyStk(s)){
    printf("Stack is empty.\n");
    return empty;
  }

  Node*temp = s->top;
  student S = temp->data;
  s->top = s->top->next;

  free(temp);

  return S;
}

/* Display drop history without destroying the stack */
void displayDropHistory(stack*s){
  if(isEmptyStk(s)){
    printf("\n No drop history. \n");
    return;
  }

  printf("\n ---Drop History (most recent first)---\n");
  Node*temp = s->top;
  int index = 1;

  while(temp != NULL){
    printf("%d. ID:%s ... Name:%s \n",index++,temp->data.studentId,temp->data.name);
    temp = temp->next;
  }
}

/* ---------------- Register Student ---------------- */
void RegStudent(Reg_list*l,waitQueue*q){
  student S;

  printf("Enter student ID number: ");
  scanf("%s",S.studentId);

  printf("Enter student name: ");
  scanf("%s",S.name);

  if(reg_count >= MAX){
    printf("Registration limit is over.\n");
    enqueue(q,S);
    return;
  }

  Node*newnode = (Node*)malloc(sizeof(Node));
  newnode->data = S;
  newnode->next = NULL;

  if(l->head == NULL){
    l->head = newnode;
  }else{
    Node*temp = l->head;
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->next = newnode;
  }

  reg_count++;
  printf("Student %s, id %s is successfully registered.\n",S.name,S.studentId);
}

/* ---------------- Remove Registered Student ---------------- */
void remove_student(Reg_list*l,waitQueue*q,stack*s){
  if(l->head == NULL){
    printf("Student not yet registered.\n");
    return;
  }

  char target_id[10];

  printf("Enter the StudentId which should be removed: ");
  scanf("%s",target_id);

  Node*curr = l->head;
  Node*prev = NULL;
  int found = 0;

  while(curr != NULL){
    if(strcmp(curr->data.studentId,target_id) == 0){
      found = 1;
      break;
    }

    prev = curr;
    curr = curr->next;
  }

  if(found == 0){
    printf("No registered id %s\n",target_id);
    return;
  }

  student dropped = curr->data;

  if(prev == NULL){
    l->head = curr->next;
  }else{
    prev->next = curr->next;
  }

  free(curr);
  reg_count--;
  printf("Dropped student %s where id %s\n",dropped.name,dropped.studentId);

  push(dropped,s);

  /* Auto update from the waiting queue if there is one */
  if(!isEmptyQ(q)){
    student next_waiting = dequeue(q);

    Node*newnode = (Node*)malloc(sizeof(Node));
    newnode->data = next_waiting;
    newnode->next = NULL;

    if(l->head == NULL){
      l->head = newnode;
    }else{
      Node*temp = l->head;
      while(temp->next != NULL){
        temp = temp->next;
      }
      temp->next = newnode;
    }
    reg_count++;
    printf("Queue updated: %s has been auto added.\n",next_waiting.name);
  }
}

/* ---------------- Undo Last Drop ---------------- */
void UndoLastDrop(Reg_list*l,waitQueue*q,stack*s){
  if(isEmptyStk(s)){
    printf("No drop to undo.\n");
    return;
  }

  student restored = pop(s);

  if(reg_count >= MAX){
    printf("Registration is full, %s has been added back to the waiting queue.\n",restored.name);
    enqueue(q,restored);
    return;
  }

  Node*newnode = (Node*)malloc(sizeof(Node));
  newnode->data = restored;
  newnode->next = NULL;

  if(l->head == NULL){
    l->head = newnode;
  }else{
    Node*temp = l->head;
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->next = newnode;
  }

  reg_count++;
  printf("Undo successful: %s, id %s has been restored.\n",restored.name,restored.studentId);
}

/* ---------------- Search Student ---------------- */
void searchStudent(Reg_list*l){
  char target_id[10];

  if(l->head == NULL){
    printf("No registered students.\n");
    return;
  }

  printf("Enter searching studentId: ");
  scanf("%s",target_id);

  Node*temp = l->head;

  while(temp != NULL){
    if(strcmp(temp->data.studentId,target_id) == 0){
      printf("Student %s with id %s is in the list.\n",temp->data.name,target_id);
      return;
    }
    temp = temp->next;
  }

  printf("Not found Id %s \n",target_id);
}

/* ---------------- Display Registered Students ---------------- */
void displayReg(Reg_list*l){
  if(l->head == NULL){
    printf("\n No registered students. \n");
    return;
  }

  printf("\n ---REGISTERED STUDENTS--- \n");
  Node*temp = l->head;
  int index = 1;

  while(temp != NULL){
    printf("%d. ID: %s  .... Name: %s\n",index++, temp->data.studentId, temp->data.name);
    temp = temp->next;
  }
}

/* ---------------- Main ---------------- */
int main(){
  int choice;
  int running = 1;
  Reg_list l;
  stack s;
  waitQueue q;

  initList(&l);
  initStack(&s);
  initQueue(&q);

  while(running){
    printf("\n=============MAIN MENU=============\n");
    printf("1. Register Student\n");
    printf("2. Drop Student \n");
    printf("3. Undo Last Drop \n");
    printf("4. Search Student \n");
    printf("5. Display Registered Students \n");
    printf("6. Display Waiting Queue \n");
    printf("7. Display Drop History \n");
    printf("8. Exit \n");
    printf("-------------------------------------\n");
    printf("Enter your choice (1-8): ");
    scanf("%d",&choice);

    switch(choice){
      case 1: RegStudent(&l,&q); break;
      case 2: remove_student(&l,&q,&s); break;
      case 3: UndoLastDrop(&l,&q,&s); break;
      case 4: searchStudent(&l); break;
      case 5: displayReg(&l); break;
      case 6: displayQueue(&q); break;
      case 7: displayDropHistory(&s); break;
      case 8:
        printf("Exiting System...\n");
        running = 0;
        break;
      default:
        printf("Invalid Choice!...Try again.\n");
    }
  }

  return 0;
}
