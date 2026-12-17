#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define BUFFER 100

typedef struct node{
int pid;
int at;
int bt;
int ct;
int tat;
int wt;
int rt;
int start;
struct node* next;
}node;

typedef struct queue{
node* front;
node* rear;
int pid;
}queue;

typedef struct stack{
node* top;
int pid;
}stack;


int readline(char *input,int size){
if(fgets(input,size,stdin)==NULL){
if(feof(stdin)){
break;
}
printf("NO INPUT TAKEN\n");
return 0;
}
int len=(int)strcspn(input,"\r\n");
if(input[len]=='\0' && !feof(stdin)){
int ch=getchar();
if(ch!='\n' && ch!=EOF){
while((ch=getchar())!='\n' && ch!=EOF);
printf("BUFFER OVERFLOW\n");
return 0;
}
}
input[len]='\0';
return 1;
}


void initQ(queue* q){
q->front=NULL;
q->rear=NULL;
q->pid=0;
}


int isempty(queue* q){
return q->front==NULL;
}


void initStack(stack* s){
s->top=NULL;
s->pid=0;
}

int emptystack(stack* s){
return s->top==NULL;
}


int searchQ(queue* q,int pid){
node* temp=q->front;
while(temp!=NULL){
if(temp->pid==pid){
return 1;
}
temp=temp->next;
}
return 0;
}


int searchstack(stack* s,int pid){
node* temp=s->top;
while(temp!=NULL){
if(temp->pid==pid){
return 1;
}
temp=temp->next;
}
return 0;
}



node* create(int pid,int at,int bt){
node* newnode=(node*)malloc(sizeof(node));
if(newnode==NULL){
return NULL;
}
newnode->pid=pid;
newnode->at=at;
newnode->bt=bt;
newnode->ct=0;
newnode->tat=0;
newnode->wt=0;
newnode->rt=0;
newnode->start=0;
newnode->next=NULL;
return newnode;
}


int insert(queue* q,node* newnode){
if(newnode==NULL){
return 0;
}
if(isempty(q)){
q->front=newnode;
q->rear=newnode;
q->pid=newnode->pid;
return 1;
}
if(newnode->at<q->front->at){
newnode->next=q->front;
q->front=newnode;
q->pid=newnode->pid;
return 1;
}
node* temp=q->front;
node* prev=NULL;
while(temp!=NULL && temp->at<=newnode->at){
prev=temp;
temp=temp->next;
}
newnode->next=temp;
prev->next=newnode;
if(temp==NULL){
q->rear=newnode;
}
return 1;
}


node* dequeue(queue* q){
if(isempty(q)){
return NULL;
}
node* temp=q->front;
q->front=q->front->next;
if(q->front==NULL){
q->rear=NULL;
q->pid=0;
}
else{
q->pid=q->front->pid;
}
temp->next=NULL;
return temp;
}


void push(stack* s,node* process){
if(process==NULL){
return;
}
process->next=s->top;
s->top=process;
s->pid=process->pid;
}


node* pop(stack* s){
if(emptystack(s)){
return NULL;
}
node* temp=s->top;
s->top=s->top->next;
if(s->top==NULL){
s->pid=0;
}
else{
s->pid=s->top->pid;
}
temp->next=NULL;
return temp;
}


void ready(queue* q){
if(isempty(q)){
printf("READY QUEUE IS EMPTY\n");
return;
}
printf("\nReady Queue:\n");
printf("FRONT -> ");
node* temp=q->front;
while(temp!=NULL){
printf("P%d",temp->pid);
if(temp->next!=NULL){
printf(" -> ");
}
temp=temp->next;
}
printf(" <- REAR\n");
printf("Front PID: %d\n",q->pid);
}



void execute(queue* readyQ,stack* completedStack){
if(isempty(readyQ)){
printf("NO PROCESS TO EXECUTE\n");
return;
}
node* temp=dequeue(readyQ);
if(emptystack(completedStack)){
temp->start=temp->at; //if stack empty no process executed then cpu start time is arrival time
}

else if(completedStack->top->ct<temp->at){
temp->start=temp->at;//if process completed at 5 and arrival of new is at 8 then cpu will start at 8
}
else{
temp->start=completedStack->top->ct; //if arrival is4 and the lst task completed was at 8 then starting time is 8
}

temp->ct=temp->start+temp->bt;//ct=cpu_Start+bt;
temp->tat=temp->ct-temp->at;//tat=ct-at;
temp->wt=temp->tat-temp->bt;//wt=tat-bt;
temp->rt=temp->wt; //rt=wt

push(completedStack,temp);
printf("\nProcess P%d Completed\n",temp->pid);
printf("Start Time: %d\n",temp->start);
printf("CT: %d TAT: %d WT: %d RT: %d\n",
temp->ct,temp->tat,temp->wt,temp->rt);
}

void display(stack* s){
if(emptystack(s)){
printf("COMPLETED STACK IS EMPTY\n");
return;
}
double totalTAT=0;
double totalWT=0;
int count=0;
printf("\nCompleted Processes:\n");
printf("PID\tAT\tBT\tCT\tTAT\tWT\tRT\n");
node* temp=s->top;
while(temp!=NULL){
printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",temp->pid,temp->at,temp->bt,temp->ct,temp->tat,temp->wt,temp->rt);
totalTAT+=temp->tat;
totalWT+=temp->wt;
count++;
temp=temp->next;
}
printf("\nAverage Turnaround Time: %.2lf",totalTAT/count);
printf("\nAverage Waiting Time: %.2lf\n",totalWT/count);
}




void gantt(stack* s){
if(emptystack(s)){
printf("NO EXECUTION HISTORY\n");
return;
}
int count=0;
node* temp=s->top;
while(temp!=NULL){
count++;
temp=temp->next;
}

node* arr[count]; //reverse krdiya taaki first implemented mile jo ki bottom of stack pe hota h
temp=s->top;
for(int i=count-1;i>=0;i--){
arr[i]=temp;
temp=temp->next;
}

printf("\nGantt Chart:\n");
for(int i=0;i<count;i++){
printf("P%d: %d - %d\n",
arr[i]->pid,arr[i]->start,arr[i]->ct);
}
}





void freelist(queue* q){
node* temp;
while(!isempty(q)){
temp=dequeue(q);
free(temp);
}
}


void freestack(stack* s){
node* temp;
while(!emptystack(s)){
temp=pop(s);
free(temp);
}
}


int main(){
char input[BUFFER];
queue readyQ;
stack completedStack;

initQ(&readyQ);
initStack(&completedStack);
while(1){
if(readline(input,BUFFER)!=1){
printf("ERROR: INVALID COMMAND\n");
continue;
}
int pid,at,bt;
char command[BUFFER];
char extra;
int fields=sscanf(input,"%99s %d %d %d %c",command,&pid,&at,&bt,&extra);

//if duplicate exists then dont create otherwise create and insert in readyQ
if(fields==4){
if(strcmp(command,"CREATE")==0){
if(pid<=0 || at<0 || bt<=0){
printf("INVALID PROCESS DETAILS\n");
continue;
}
if(searchQ(&readyQ,pid) || searchstack(&completedStack,pid)){
printf("DUPLICATE PROCESS ID\n");
continue;
}
node* newnode=create(pid,at,bt);
if(newnode==NULL){
printf("MEMORY ALLOCATION FAILED\n");
break;
}
if(!insert(&readyQ,newnode)){
free(newnode);
printf("PROCESS INSERTION FAILED\n");
break;
}
printf("Process P%d created\n",pid);
}
else{
printf("INVALID COMMAND\n");
}
}

else if(fields==1){
if(strcmp(command,"READY")==0){
ready(&readyQ);
}
else if(strcmp(command,"EXECUTE")==0){
execute(&readyQ,&completedStack);
}
else if(strcmp(command,"DISPLAY")==0){
display(&completedStack);
}
else if(strcmp(command,"GANTT")==0){
gantt(&completedStack);
}
else if(strcmp(command,"EXIT")==0){
printf("Program Terminated\n");
break;
}
else{
printf("INVALID COMMAND\n");
}
}

else{
printf("INVALID COMMAND FORMAT\n");
}
}
freelist(&readyQ);
freestack(&completedStack);
return 0;
}
