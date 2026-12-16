#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<limits.h>
#define BUFFER 100

typedef struct tasknode{
int id;
char name[50];
int status;     //0 means waiting and 1 is completed
struct tasknode* next;
}tasknode;

typedef struct masterlist{
tasknode* head;
tasknode* tail;
}masterlist;

typedef struct node{ //node for stack and queuey
int id;
struct node* next;
}node;

typedef struct queue{
node* front;
node* rear;
}queue;

typedef struct stack{
node* top;
}stack;



int readline(char* input,int size){
if(fgets(input,size,stdin)==NULL){
if(feof(stdin)) return -1;
printf("Error: no input taken.\n");
return 0;
}
int len=(int)strcspn(input,"\r\n");
if(input[len]=='\0' && !feof(stdin)){
int ch=getchar();
if(ch!='\n' && ch!=EOF){
while((ch=getchar())!='\n' && ch!=EOF);
printf("Error: buffer overflow.\n");
return 0;
}
}
input[len]='\0';
return 1;
}



int read_int(int *num){
char input[BUFFER];
char* endptr;
if(readline(input,BUFFER)!=1){
printf("Error: unable to read input.\n");
return 0;
}
long val=strtol(input,&endptr,10);
if(input==endptr){
printf("Error: invalid input.\n");
return 0;
}
while(isspace(*endptr)) endptr++;
if(*endptr!='\0' || val<0 || val>INT_MAX){
printf("Error: invalid input.\n");
return 0;
}
*num=(int)val;
return 1;
}                 



void initializeMasterList(masterlist* l){
l->head=NULL;
l->tail=NULL;
}

void initializeQueue(queue* q){
q->front=NULL;
q->rear=NULL;
}

void initializeStack(stack* s){
s->top=NULL;
}



int enqueue(queue* q,int id){
node* newNode=(node*)malloc(sizeof(node));
if(newNode==NULL){
printf("Error: memory allocation failed.\n");
return 0;
}
newNode->id=id;
newNode->next=NULL;
if(q->front==NULL){ //if queue is empty
q->front=newNode;
q->rear=newNode;
}
else{
q->rear->next=newNode;
q->rear=newNode;
}
return 1;
}

node* dequeue(queue* q){
if(q->front==NULL){
return NULL;
}
node* temp=q->front;
q->front=q->front->next;
if(q->front==NULL){ //if after deleting queue becomes empty
q->rear=NULL;
}
temp->next=NULL;
return temp;
}




int push(stack* s,int id){
node* newNode=(node*)malloc(sizeof(node));
if(newNode==NULL){
printf("Error: memory allocation failed.\n");
return 0;
}
newNode->id=id;
newNode->next=s->top;
s->top=newNode;
return 1;
}


node* pop(stack* s){
if(s->top==NULL){
return NULL;
}
node* temp=s->top;
s->top=s->top->next;
temp->next=NULL;
return temp;
}



tasknode* findTask(masterlist* l,int id){
if(l==NULL) return NULL;
tasknode* temp=l->head;
while(temp!=NULL){
if(temp->id==id) return temp;
temp=temp->next;
}
return NULL;
}

int addTask(masterlist* l,queue* q,int id,char* name){
if(findTask(l,id)!=NULL){
printf("DUPLICATE TASK\n");
return 0;
}
//if its not found in the masterlist then m,ake it 
tasknode* newTask=(tasknode*)malloc(sizeof(tasknode));
if(newTask==NULL){
printf("Error: memory allocation failed.\n");
return 0;
}
newTask->id=id;
strcpy(newTask->name,name);
newTask->status=0; //waiting 
newTask->next=NULL;

//entry of task in queue to wait
if(!enqueue(q,id)){
free(newTask);
return 0;
}

//also entry in the masterlist
if(l->head==NULL){
l->head=newTask;
l->tail=newTask;
}
else{
l->tail->next=newTask;
l->tail=newTask;
}
printf("Task %d added\n",id);
return 1;
}



void processTask(queue* q,stack* s,masterlist* l){
//in processing take out from queue then enter in stack and update the status in masterlist to completed1 from waiting0
if(q->front==NULL){
printf("NO TASKS TO PROCESS\n");
return;
}
int id=q->front->id;
tasknode* task=findTask(l,id);//to check that this node is in master list & fetch it
if(task==NULL) return;
if(!push(s,id)) return;//push to stack
node* removed=dequeue(q);
free(removed);
task->status=1; //update to 1 compeletd in masterlist
printf("Processed: %d %s\n",task->id,task->name);
}

void undoTask(queue* q,stack* s,masterlist* l){
if(s->top==NULL){
printf("NOTHING TO UNDO\n");
return;
}
int id=s->top->id;
tasknode* task=findTask(l,id);
if(task==NULL) return;
if(!enqueue(q,id)) return;
node* removed=pop(s);
free(removed);
task->status=0;
printf("Undo successful: %d\n",id);
}



void displayStatus(masterlist* l,int id){ //status vali saari chize list se hi pta chlti h
tasknode* task=findTask(l,id);
if(task==NULL){
printf("TASK NOT FOUND\n");
return;
}
if(task->status==1){
printf("%d %s COMPLETED\n",task->id,task->name);
}
else{
printf("%d %s WAITING\n",task->id,task->name);
}
}



void displayTasks(masterlist* l){
if(l->head==NULL){
printf("NO TASKS\n");
return;
}
printf("Task Register:\n");
tasknode* temp=l->head;
while(temp!=NULL){
if(temp->status==1){
printf("%d %s COMPLETED\n",temp->id,temp->name);
}
else{
printf("%d %s WAITING\n",temp->id,temp->name);
}
temp=temp->next;
}
}


void freeList(masterlist* l){
if(l!=NULL){
tasknode* temp=l->head;
while(temp!=NULL){
tasknode* next=temp->next;
free(temp);
temp=next;
}
free(l);
}
}

void freeQ(queue* q){
if(q!=NULL){
while(q->front!=NULL){
node* temp=dequeue(q);
free(temp);
}
free(q);
}
}

void freeSt(stack* s){
if(s!=NULL){
while(s->top!=NULL){
node* temp=pop(s);
free(temp);
}
free(s);
}
}

void freeMemory(masterlist* l,queue* q,stack* s){
freeList(l);
freeQ(q);
freeSt(s);
}




int main(){
char input[BUFFER];
//number of commands read krenge
int n;
if(!read_int(&n)) return 0;

//master task register mtlb masterlist initialize krenge
masterlist* l=(masterlist*)malloc(sizeof(masterlist));
if(l==NULL) return 0;
initializeMasterList(l);

//wait queue
queue* waitingQ=(queue*)malloc(sizeof(queue));
if(waitingQ==NULL){
freeMemory(l,NULL,NULL);
return 0;
}
initializeQueue(waitingQ);

//completed actions in the stack
stack* completedSt=(stack*)malloc(sizeof(stack));
if(completedSt==NULL){
freeMemory(l,waitingQ,NULL);
return 0;
}
initializeStack(completedSt);

//now reading each command
for(int i=0;i<n;i++){
if(readline(input,BUFFER)!=1){
printf("ERROR: INVALID COMMAND\n");
continue;
}
char command[BUFFER];
char name[50];
char extra;
int id;
int fields=sscanf(input,"%99s %d %49s %c",command,&id,name,&extra);

if(fields==3 && strcmp(command,"ADD")==0){
if(id>=0 && id<=1000000){
addTask(l,waitingQ,id,name);
}
}

else if(fields==1 && strcmp(command,"PROCESS")==0){
processTask(waitingQ,completedSt,l);
}

else if(fields==1 && strcmp(command,"UNDO")==0){
undoTask(waitingQ,completedSt,l);
}

else if(fields==2 && strcmp(command,"STATUS")==0){
displayStatus(l,id);
}

else if(fields==1 && strcmp(command,"DISPLAY")==0){
displayTasks(l);
}

else if(fields==1 && strcmp(command,"EXIT")==0){
break;
}

else{
printf("Error: invalid command.\n");
}
}
freeMemory(l,waitingQ,completedSt);
return 0;
}
