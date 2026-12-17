#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define BUFFER 100

typedef struct node{
int pid;
char name[50];
int priority;
int burst;
struct node* prev;
struct node* next;
}node;

typedef struct doublyList{
node* head;
node* tail;
}doublyList; 


void initialieDoublyList(doublyList *dl){
dl->head=NULL;
dl->tail=NULL;
}




int readline(char* input,int size){
if(fgets(input,size,stdin)==NULL){
if(feof(stdin)){
return 0;
}
printf("INPUT ERROR\n");
return -1;
}
int len=(int)strcspn(input,"\r\n");
if(input[len]=='\0' && !feof(stdin)){
int ch=getchar();
if(ch!='\n' && ch!=EOF){
while((ch=getchar())!='\n' && ch!=EOF);
printf("BUFFER OVERFLOW\n");
return -1;
}
}
input[len]='\0';
return 1;
}



node* createNode(int pid,char* name,int priority,int burst){
node* newnode=(node*)malloc(sizeof(node));
if(newnode==NULL){
printf("Memory Allocation Failed\n");
return NULL;
}
newnode->pid=pid;
strcpy(newnode->name,name);
newnode->priority=priority;
newnode->burst=burst;
newnode->next=NULL;
newnode->prev=NULL;
return newnode;
}


int listEmpty(doublyList* dl){
if(dl->head==NULL && dl->tail==NULL) return 1;
return 0;
}



int search(int pid,doublyList* dl){
node* temp=dl->head;
while(temp!=NULL){
if(temp->pid==pid)return 1;
temp=temp->next;
}
return 0;
}



int insertFront(doublyList* dl, int pid,char* name,int priority,int burst){

if(search(pid,dl)){
printf("DUPLICATE PID FOUND.\n");
return 0;
}

node* newnode=createNode(pid,name,priority,burst);
if(newnode==NULL) return 0;
//ab check krenge empty hai ya nhi
if(listEmpty(dl)){
dl->head=newnode;
dl->tail=newnode;
return 1;
}
newnode->next=dl->head;
dl->head->prev=newnode;
dl->head=newnode;
return 1;
}

int insertEnd(doublyList* dl, int pid,char* name,int priority,int burst){
if(search(pid,dl)){
printf("DUPLICATE PID FOUND.\n");
return 0;
}
node* newnode=createNode(pid,name,priority,burst);
if(newnode==NULL) return 0;
if(listEmpty(dl)){
dl->head=newnode;
dl->tail=newnode;
return 1;
}
dl->tail->next=newnode;
newnode->prev=dl->tail;
dl->tail=newnode;
return 1;
}



void displayForward(doublyList* dl){
if(listEmpty(dl)){
printf("LIST IS EMPTY\n");
return;
}
node* temp=dl->head;
printf("FORWARD:\n");
while(temp!=NULL){
printf("%d | %s | priority %d | burst %d\n",temp->pid,temp->name,temp->priority,temp->burst);
temp=temp->next;
}
}

void displayBackward(doublyList *dl){
if(listEmpty(dl)){
printf("LIST IS EMPTY\n");
return;
}
node* temp=dl->tail;
while(temp!=NULL){
printf("%d | %s | priority %d | burst %d\n",temp->pid,temp->name,temp->priority,temp->burst);
temp=temp->prev;
}
}


int insertAfter(doublyList* dl, int prev_pid,int next_pid,char* next_name,int next_priority,int next_burst){
if(!search(prev_pid,dl)){
printf("ERROR: PROCESS %d NOT FOUND.\n",prev_pid);
return 0;
}

if(search(next_pid,dl)){
printf("DUPLICATE PID FOUND.\n");
return 0;
}

node* nextnode=createNode(next_pid,next_name,next_priority,next_burst);
if(nextnode==NULL) return 0;
if(dl->head==dl->tail || dl->tail->pid==prev_pid){
dl->tail->next=nextnode;
nextnode->prev=dl->tail;
dl->tail=nextnode;
return 1;
}

node* temp=dl->head;
while(temp->pid!=prev_pid){
temp=temp->next;
}
 
nextnode->next=temp->next;
temp->next->prev=nextnode;
temp->next=nextnode;
nextnode->prev=temp;
return 1;
}



int Delete(int pid,doublyList* dl){
if(listEmpty(dl)){
printf("LIST IS EMPTY\n");
return 0;
}
if(!search(pid,dl)){
printf("ERROR: process %d not found\n",pid);
return 0;
}

if(dl->head==dl->tail){
free(dl->head);
dl->head=NULL;
dl->tail=NULL;
return 1;
}
if(dl->head->pid==pid){
node *temp=dl->head;
dl->head=dl->head->next;
dl->head->prev=NULL;
free(temp);
return 1;
}
if(dl->tail->pid==pid){
node *temp=dl->tail;
dl->tail=dl->tail->prev;
dl->tail->next=NULL;
free(temp);
return 1;
}

node* temp=dl->head;
while(temp!=NULL && temp->pid!=pid){
temp=temp->next;
}
temp->prev->next=temp->next;
temp->next->prev=temp->prev;
free(temp);
return 1;
}


void freeList(doublyList* dl){
node* temp=dl->head;
while(temp!=NULL){
node* next=temp->next;
free(temp);
temp=next;
}
dl->head=NULL;
dl->tail=NULL;
}


int main(){
doublyList dl;
initialieDoublyList(&dl);

char input[BUFFER];
char command[20],option[20],name[50],extra;
int pid,prev_pid,priority,burst,status;

while(1){
status=readline(input,sizeof(input));
if(status==0) break;  //feof of stdin ho gya to khtm hi hai poora khali hai buffer
if(status==-1) continue;

if(sscanf(input,"%19s",command)!=1) continue;


//EXIT
if(strcmp(command,"exit")==0){
if(sscanf(input,"%19s %c",command,&extra)==1){
break;
}
printf("INVALID INPUT\n");
continue;
}




//INSERT
if(strcmp(command,"INSERT")==0){

if(sscanf(input,"%*s %19s",option)!=1){
printf("INVALID INPUT\n");
continue;
}
//INSERT FRONT
if(strcmp(option,"FRONT")==0){
if(sscanf(input,"%*s %*s %d %49s %d %d %c",&pid,name,&priority,&burst,&extra)==4){  // %*s->this means read but dont store i.e. skip 
if(insertFront(&dl,pid,name,priority,burst)){
printf("PROCESS INSERTED SUCCESSFULLY\n");
}
}
else{
printf("INVALID INPUT\n");
}
}
//INSERT END
else if(strcmp(option,"END")==0){
if(sscanf(input,"%*s %*s %d %49s %d %d %c",&pid,name,&priority,&burst,&extra)==4){
if(insertEnd(&dl,pid,name,priority,burst)){
printf("PROCESS INSERTED SUCCESSFULLY\n");
}
}
else{
printf("INVALID INPUT\n");
}
}
//INSERT AFTER
else if(strcmp(option,"AFTER")==0){
if(sscanf(input,"%*s %*s %d %d %49s %d %d %c",&prev_pid,&pid,name,&priority,&burst,&extra)==5){
if(insertAfter(&dl,prev_pid,pid,name,priority,burst)){
printf("PROCESS INSERTED SUCCESSFULLY\n");
}
}
else{
printf("INVALID INPUT\n");
}
}

else{
printf("INVALID INSERT OPTION\n");
}
}




//DISPLAY
else if(strcmp(command,"DISPLAY")==0){

if(sscanf(input,"%*s %19s %c",option,&extra)==1){
//DISPLAY FORWARD
if(strcmp(option,"FORWARD")==0){
displayForward(&dl);
}

//DISPLAY BACKWARD 
else if(strcmp(option,"BACKWARD")==0){
displayBackward(&dl);
}

else{
printf("INVALID DISPLAY OPTION\n");
}
}
else{
printf("INVALID INPUT\n");
}
}



//SEARCH
else if(strcmp(command,"SEARCH")==0){

if(sscanf(input,"%*s %d %c",&pid,&extra)==1){

if(search(pid,&dl)){
printf("PROCESS %d FOUND\n",pid);
}
else{
printf("PROCESS %d NOT FOUND\n",pid);
}
}
else{
printf("INVALID INPUT\n");
}
}


//DELETE
else if(strcmp(command,"DELETE")==0){

if(sscanf(input,"%*s %d %c",&pid,&extra)==1){
if(Delete(pid,&dl)){
printf("PROCESS DELETED SUCCESSFULLY\n");
}
}
else{
printf("INVALID INPUT\n");
}
}

else{
printf("INVALID COMMAND\n");
}
}


freeList(&dl);
return 0;
}