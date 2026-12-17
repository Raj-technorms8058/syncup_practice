#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<string.h>
#include<ctype.h>
#define BUFFER 100

typedef struct node{
int pid;
char pname[20];
int priority;
int bt;
int status;
struct node* next;
}node;

typedef struct list{
node* head;
node* tail;
}list;

void initializeList(list* l){
l->head=NULL;
l->tail=NULL;
}

typedef struct qnode{
int pid;
struct qnode* next;
}qnode;

typedef struct queue{
qnode* front;
qnode* rear;
int size;
int capacity;
}queue;

void initializeQ(queue* q,int capacity){
q->front=NULL;
q->rear=NULL;
q->size=0;
q->capacity=capacity;
}

typedef struct stacknode{
int pid;
struct stacknode* next;
}stacknode;

typedef struct stack{
stacknode* top;
}stack;

void initializeStack(stack *s){
s->top=NULL;
}

typedef struct hashnode{
int pid;
node* process;
struct hashnode* next;
}hashnode;

typedef struct hashmap{
hashnode** buckets;
int capacity;
}hashmap;

int initializehashmap(hashmap* h,int capacity){
h->capacity=capacity;
h->buckets=(hashnode**)calloc(capacity,sizeof(hashnode*));
if(h->buckets==NULL){
printf("Memory allocation failed.\n");
return 0;
}
return 1;
}

int readline(char* input,int size){
if(fgets(input,size,stdin)==NULL){
printf("ERROR:NO INPUT TAKEN");
return 0;
}
int len=(int)strcspn(input,"\r\n");
if(input[len]=='\0' && !feof(stdin)){
int ch=getchar();
if(ch!='\n' && ch!=EOF){
while((ch=getchar())!='\n' && ch!=EOF);
printf("ERROR:BUFFER OVERFLOW");
return 0;
}
}
input[len]='\0';
return 1;
}

int readMQ(int* M,int* Q){
char input[BUFFER];
if(!readline(input,BUFFER)) return 0;
char extra;
if(sscanf(input,"%d %d %c",M,Q,&extra)!=2){
printf("ERROR: Wrong capacity, size or input\n");
return 0;
}
if(*M<1 || *M>100 || *Q<1 || *Q>100){
printf("ERROR: Above or below constrained size and capacity\n");
return 0;
}
return 1;
}

int readint(int *num){
char input[BUFFER];
char* endptr;
if(!readline(input,BUFFER)) return 0;
long value=strtol(input,&endptr,10);
if(input==endptr){
printf("ERROR: No. of operations invalid.");
return 0;
}
while(isspace(*endptr)) endptr++;
if(*endptr!='\0' || value<1 || value>200){
printf("ERROR: INVALID INPUT FOR NUMBER OF OPERATIONS\n");
return 0;
}
*num=(int)value;
return 1;
}

int hashFunction(hashmap* m,int key){
return ((key%m->capacity)+m->capacity)%m->capacity;
}

node* searchMap(hashmap* m,int pid){
int index=hashFunction(m,pid);
hashnode* temp=m->buckets[index];
while(temp!=NULL){
if(temp->pid==pid){
return temp->process;
}
temp=temp->next;
}
return NULL;
}


int enqueue(queue* q,qnode* newnode){
if(q->size==q->capacity){
return 0;
}
newnode->next=NULL;
if(q->rear==NULL){
q->front=newnode;
q->rear=newnode;
}
else{
q->rear->next=newnode;
q->rear=newnode;
}
q->size++;
return 1;
}


//remove process from ready queue
int dequeue(queue* q,int* pid){
if(q->front==NULL){
return 0;
}
qnode* temp=q->front;
*pid=temp->pid;
q->front=q->front->next;
if(q->front==NULL){
q->rear=NULL;
}
q->size--;
free(temp);
return 1;
}


//push completed process into stack
int push(stack* s,stacknode* newnode){
newnode->next=s->top;
s->top=newnode;
return 1;
}

//pop completed process from stack
int pop(stack* s,int* pid){
if(s->top==NULL){
return 0;
}
stacknode* temp=s->top;
*pid=temp->pid;
s->top=s->top->next;
free(temp);
return 1;
}


//insert process into hashmap
int insertHashMap(hashmap* m,hashnode* newnode,int pid,node* process){
int index=hashFunction(m,pid);
newnode->pid=pid;
newnode->process=process;
newnode->next=m->buckets[index];
m->buckets[index]=newnode;
return 1;
}



int createProcess(list *l,queue *q,hashmap *m,int pid,char* name, int priority,int bt){

//now check duplicate pid in map
if(searchMap(m,pid)!=NULL){
printf("PROCESS ALREADY EXISTS\n");
return 0;
}

//now check htat we can fill in queue or not
if(q->size==q->capacity){
printf("READY QUEUE FULL\n");
return 0;
}


//new process node
node* newprocess=(node*)malloc(sizeof(node));
if(newprocess==NULL){
printf("Memory allocation failed.\n");
return 0;
}
//new queuenode
qnode* newqnode=(qnode*)malloc(sizeof(qnode));
if(newqnode==NULL){
free(newprocess);
printf("Memory allocation failed.\n");
return 0;
}
//new hash node since not duplicate
hashnode* newhashnode=(hashnode*)malloc(sizeof(hashnode));
if(newhashnode==NULL){
free(newprocess);
free(newqnode);
printf("Memory allocation failed.\n");
return 0;
}


//ab saare node allocate ho chuke lets fill in linked list after initlaizing
newprocess->pid=pid;
strcpy(newprocess->pname,name);
newprocess->priority=priority;
newprocess->bt=bt;
newprocess->status=0;
newprocess->next=NULL;
if(l->head==NULL){
l->head=newprocess;
l->tail=newprocess;
}
else{
l->tail->next=newprocess;
l->tail=newprocess;
}

//lets fill in queue
newqnode->pid=pid;
if(!enqueue(q,newqnode)){
free(newprocess);
free(newqnode);
free(newhashnode);
return 0;
}


//lets fill in map now
insertHashMap(m,newhashnode,pid,newprocess);
printf("Process %d created successfully\n",pid);
return 1;
}




int executeProcess(queue* q,stack* s,hashmap* m){
//check krenge ki ready queue is empty or not
if(q->front==NULL){
printf("NO READY PROCESS\n");
return 0;
}
//get process id from q->front and get the processfrom hashmap
int pid=q->front->pid;
node* process=searchMap(m,pid);
if(process==NULL){
printf("PROCESS NOT FOUND\n");
return 0;
}
//allocate stack node before removing from queue
stacknode* newstacknode=(stacknode*)malloc(sizeof(stacknode));
if(newstacknode==NULL){
printf("Memory allocation failed.\n");
return 0;
}
//remove process from ready queue
if(!dequeue(q,&pid)){
free(newstacknode);
return 0;
}
//execute process
printf("\nExecuting: %d %s\n",process->pid,process->pname);
//complete process
process->status=1;
printf("Process %d completed\n",pid);
//push completed PID into stack
newstacknode->pid=pid;
push(s,newstacknode);
return 1;
}






int searchProcess(hashmap* m,int pid){
node* process=searchMap(m,pid);
if(process==NULL){
printf("PROCESS NOT FOUND\n");
return 0;
}
printf("\nProcess Found:\n");
printf("PID: %d\n",process->pid);
printf("Name: %s\n",process->pname);
printf("Priority: %d\n",process->priority);
printf("Burst Time: %d\n",process->bt);
if(process->status==0){
printf("Status: READY\n");
}
else{
printf("Status: COMPLETED\n");
}
return 1;
}





int rollbackProcess(queue* q,stack* s,hashmap* m){
//check if completed stack is empty
if(s->top==NULL){
printf("NO COMPLETED PROCESS TO RESTOR\n");
return 0;
}

//check if queue is full bcoz in full queue u cannot rollback from s and enquee in q
if(q->size==q->capacity){
printf("READY QUEUE FULL\n");
return 0;
}

//get PID from stack top
int pid=s->top->pid;
node* process=searchMap(m,pid);
if(process==NULL){
printf("PROCESS NOT FOUND\n");
return 0;
}

//allocate queue node before removing from stack
qnode* newqnode=(qnode*)malloc(sizeof(qnode));
if(newqnode==NULL){
printf("Memory allocation failed.\n");
return 0;
}
//initialize queue node
newqnode->pid=pid;
//pop completed process from stack
if(!pop(s,&pid)){
free(newqnode);
return 0;
}
//update process status to 0 again
process->status=0;
//enqueue process at rear
enqueue(q,newqnode);
printf("Rollback successful: %d\n",pid);
return 1;
}



//display all processes in list
int displayProcesses(list* l){
if(l->head==NULL){
printf("NO REGISTERED PROCESSES\n");
return 0;
}
printf("\nProcess Registry:\n");
node* temp=l->head;
while(temp!=NULL){
printf("%d %s %d %d ",temp->pid,temp->pname,temp->priority,temp->bt);
if(temp->status==0){
printf("READY\n");
}
else{
printf("COMPLETED\n");
}
temp=temp->next;
}
return 1;
}




//display pid that are waiting in ready queue
int displayReadyQueue(queue* q){
if(q->front==NULL){
printf("READY QUEUE EMPTY\n");
return 0;
}
printf("\nReady Queue:\n");
qnode* temp=q->front;
while(temp!=NULL){
printf("%d",temp->pid);
if(temp->next!=NULL){
printf(" ");
}
temp=temp->next;
}
printf("\n");
return 1;
}


void freeAll(list* l,queue* q,stack* s,hashmap* m){
//free linked list
node* current=l->head;
while(current!=NULL){
node* temp=current;
current=current->next;
free(temp);
}
l->head=NULL;
l->tail=NULL;

//free ready queue
qnode* currq=q->front;
while(currq!=NULL){
qnode* temp=currq;
currq=currq->next;
free(temp);
}
q->front=NULL;
q->rear=NULL;
q->size=0;

//free completed stack
stacknode* currs=s->top;
while(currs!=NULL){
stacknode* temp=currs;
currs=currs->next;
free(temp);
}
s->top=NULL;

//free hashmap nodes
if(m->buckets!=NULL){
for(int i=0;i<m->capacity;i++){
hashnode* currh=m->buckets[i];
while(currh!=NULL){
hashnode* temp=currh;
currh=currh->next;
free(temp);
}
}
free(m->buckets);
m->buckets=NULL;
}
}

int main(){

char input[BUFFER];
int M,Q;
if(!readMQ(&M,&Q)){
return 0;
}

list l;
initializeList(&l);
queue q;
initializeQ(&q,Q);
stack s;
initializeStack(&s);
hashmap m;
if(!initializehashmap(&m,M)){
printf("ERROR:INITIALIZATION ERROR, MEMORY ALLOCATION FAILURE");
return 0;
}

int N;
if(!readint(&N)){
freeAll(&l,&q,&s,&m);
return 0;
}

char command[20];
char name[20];
int pid,priority,bt;

for(int i=0;i<N;i++){

if(!readline(input,BUFFER)){
freeAll(&l,&q,&s,&m);
return 0;
}

char extra;
int fields=sscanf(input,"%19s %d %19s %d %d %c",command,&pid,name,&priority,&bt,&extra);
if(fields<1){
continue;
}

if(fields>5){
printf("ERROR:INVALID COMMAND LINE ,contains extra variables");
continue;
}

if(fields==5 && strcmp(command,"CREATE")==0){
if(pid<1 || pid>99999 || priority<1 || priority>10 || bt<1 || bt>1000){
printf("ERROR: PID or priority or burst time is out of constraints\n");
continue;
}
createProcess(&l,&q,&m,pid,name,priority,bt);
}

else if(fields==1 && strcmp(command,"EXECUTE")==0){
executeProcess(&q,&s,&m);
}

else if(fields==2 && strcmp(command,"SEARCH")==0){
if(pid<1 || pid>99999){
printf("ERROR: INVALID PID\n");
continue;
}
searchProcess(&m,pid);
}

else if(fields==1 && strcmp(command,"ROLLBACK")==0){
rollbackProcess(&q,&s,&m);
}

else if(fields==1 && strcmp(command,"DISPLAY")==0){
displayProcesses(&l);
}

else if(fields==1 && strcmp(command,"READY")==0){
displayReadyQueue(&q);
}

else if(fields==1 && strcmp(command,"EXIT")==0){
freeAll(&l,&q,&s,&m);
return 0;
}

} //end of all operations for lopp end
freeAll(&l,&q,&s,&m);
return 0;
}
