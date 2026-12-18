#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define BUFFER 150

typedef struct node{
int pid;
char name[50];
int score;
int lives;
struct node* next;
}node;

//singly circular linked list also we need to store our current node

typedef struct clist{
node* head;
node* tail;
node* curr;
}clist;

void initializeList(clist *cl){
cl->head=NULL;
cl->tail=NULL;
cl->curr=NULL;
}

int readline(char* input,int size){
if(fgets(input,size,stdin)==NULL){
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


int listEmpty(clist * cl){
if(cl->head==NULL && cl->tail==NULL) return 1;
return 0;
}


int playerExists(clist* cl,int pid){
if(listEmpty(cl)){
return 0;
}
node* temp=cl->head;
while(1){
if(temp->pid==pid) return 1;
temp=temp->next;
if(temp==cl->head) break;
}
return 0;
}

node* createnode(int pid, char* name, int score,int lives){
node* newnode=(node*)malloc(sizeof(node));
if(newnode==NULL){
printf("MEMORY ALLOCATION FAILURE\n");
return NULL;
}
newnode->pid=pid;
strcpy(newnode->name,name);
newnode->score=score;
newnode->lives=lives;
newnode->next=NULL;
return newnode;
}



int addPlayer(clist *cl, int pid, char* name,int score,int lives){

if(playerExists(cl,pid)){
printf("Duplicate Player ID, player already exists\n");
return 0;
}

if(score<0 || lives<=0){
printf("Invalid score or lives\n");
return 0;
}

node* newnode=createnode(pid,name,score,lives);
if(newnode==NULL) return 0;

if(listEmpty(cl)){
cl->head=newnode;
cl->tail=newnode;
cl->curr=newnode;
newnode->next=newnode;
printf("Player registered successfully\n");
return 1;
}

newnode->next=cl->head;
cl->tail->next=newnode;
cl->tail=newnode;
printf("Player registered successfully\n");
return 1;
}


int updateScore(clist* cl,int points){
if(listEmpty(cl)){
printf("Tournament list is Empty\n");
return 0;
}
if(points<0){
printf("Invalid points\n");
return 0;
}
if(cl->curr->score>INT_MAX-points){
printf("Score limit exceeded\n");
return 0;
}
cl->curr->score += points;
printf("Score updated successfully\n");
return 1;
}


void searchPlayer(clist* cl, int pid){
if(listEmpty(cl)){
printf("List Empty.\n");
return;
}
if(!playerExists(cl,pid)){
printf("Player with pid %d does not exist, not found\n",pid);
return;
}
node* temp=cl->head;
while(1){
if(temp->pid==pid){
printf("PID:%d | Name:%s | Score:%d |Lives:%d\n",temp->pid,temp->name,temp->score,temp->lives);
return;
}
temp=temp->next;
}
}



int removePlayer(clist* cl,int pid){
if(listEmpty(cl)){
printf("LIST IS EMPTY\n");
return 0;
}
if(!playerExists(cl,pid)){
printf("No player with %d pid to remove found\n",pid);
return 0;
}

//akela ho node
if(cl->head==cl->tail){
node* temp=cl->head;
cl->head=NULL;
cl->tail=NULL;
cl->curr=NULL;
free(temp);
printf("Player removed successfully\n");
return 1;
}


//if head to be deleted
if(cl->head->pid==pid){
node* temp=cl->head;
cl->head=cl->head->next;
cl->tail->next=cl->head;

if(cl->curr==temp){
cl->curr=cl->head;
}

free(temp);
printf("player removed successfully\n");
return 1;
}


//node to remove is tail
if(cl->tail->pid==pid){
node* temp=cl->head;
node* del=cl->tail;
while(temp->next!=cl->tail){
temp=temp->next;
}
cl->tail=temp;
cl->tail->next=cl->head;

if(cl->curr==del){
cl->curr=cl->head;
}

free(del);
printf("Player removed successfully\n");
return 1;
}


//kahin bich ka node
node* temp=cl->head;
node* prev=NULL;
while(temp->pid!=pid){
prev=temp;
temp=temp->next;
}
prev->next=temp->next;

if(cl->curr==temp){
cl->curr=temp->next;
}

free(temp);
printf("Player removed successfully\n");
return 1;
}



void displayPlayers(clist* cl){
if(listEmpty(cl)){
printf("Tournament list is Empty\n");
return;
}
//current node se display
node* temp=cl->curr;
printf("Current Tournament Order:\n");
while(1){
printf("%d %s %d %d\n",temp->pid,temp->name,temp->score,temp->lives);
temp=temp->next;
if(temp==cl->curr) break;
}
}


int loseLife(clist* cl){
if(listEmpty(cl)){
printf("Tournament list is Empty\n");
return 0;
}
node* temp=cl->curr;
temp->lives--;
printf("Player %d lost one life\n",temp->pid);
if(temp->lives==0){
if(removePlayer(cl,temp->pid)){
printf("Player eliminated from tournament\n");
}
}
return 1;
}


void nextTurn(clist* cl){
if(listEmpty(cl)){
printf("Tournament list is Empty\n");
return;
}
cl->curr=cl->curr->next;
printf("Current Player: %d %s\n",cl->curr->pid,cl->curr->name);
}


void winner(clist* cl){
if(listEmpty(cl)){
printf("Tournament list is Empty\n");
return;
}
if(cl->head==cl->tail){
printf("Tournament Winner:\n");
printf("PID:%d | Name:%s | Score:%d | Lives:%d\n",cl->head->pid,cl->head->name,cl->head->score,cl->head->lives);
}
else{
printf("Tournament is still in progress\n");
}
}


void freeList(clist* cl){
if(listEmpty(cl)){
return;
}
node* temp=cl->head;
node* next=NULL;
while(temp!=cl->tail){
next=temp->next;
free(temp);
temp=next;
}
free(cl->tail);
cl->head=NULL;
cl->tail=NULL;
cl->curr=NULL;
printf("Memory released successfully\n");
}



int main(){
clist cl;
initializeList(&cl);

char input[BUFFER];
char command[30];
char name[50];
char extra;
int pid,score,lives,points;
int status;

while(1){
status=readline(input,BUFFER);
if(status==0) break;
if(input[0]=='\0') continue;
int count=sscanf(input,"%29s",command);
if(count!=1) continue;

if(strcmp(command,"ADD_PLAYER")==0){
count=sscanf(input,"%29s %d %49s %d %d %c",command,&pid,name,&score,&lives,&extra);
if(count!=5){
printf("Invalid input\n");
continue;
}
if(pid<=0){
printf("Player ID must be positive\n");
continue;
}
addPlayer(&cl,pid,name,score,lives);
}

else if(strcmp(command,"NEXT_TURN")==0){
count=sscanf(input,"%29s %c",command,&extra);
if(count!=1){
printf("Invalid input\n");
continue;
}
nextTurn(&cl);
}

else if(strcmp(command,"UPDATE_SCORE")==0){
count=sscanf(input,"%29s %d %c",command,&points,&extra);
if(count!=2){
printf("Invalid input\n");
continue;
}
updateScore(&cl,points);
}

else if(strcmp(command,"LOSE_LIFE")==0){
count=sscanf(input,"%29s %c",command,&extra);
if(count!=1){
printf("Invalid input\n");
continue;
}
loseLife(&cl);
}

else if(strcmp(command,"REMOVE_PLAYER")==0){
count=sscanf(input,"%29s %d %c",command,&pid,&extra);
if(count!=2){
printf("Invalid input\n");
continue;
}
if(pid<=0){
printf("Invalid Player ID\n");
continue;
}
removePlayer(&cl,pid);
}

else if(strcmp(command,"SEARCH_PLAYER")==0){
count=sscanf(input,"%29s %d %c",command,&pid,&extra);
if(count!=2){
printf("Invalid input\n");
continue;
}
if(pid<=0){
printf("Invalid Player ID\n");
continue;
}
searchPlayer(&cl,pid);
}

else if(strcmp(command,"DISPLAY_PLAYERS")==0){
count=sscanf(input,"%29s %c",command,&extra);
if(count!=1){
printf("Invalid input\n");
continue;
}
displayPlayers(&cl);
}

else if(strcmp(command,"WINNER")==0){
count=sscanf(input,"%29s %c",command,&extra);
if(count!=1){
printf("Invalid input\n");
continue;
}
winner(&cl);
}

else if(strcmp(command,"EXIT")==0){
count=sscanf(input,"%29s %c",command,&extra);
if(count!=1){
printf("Invalid input\n");
continue;
}
break;
}

else{
printf("Invalid command\n");
}
}

freeList(&cl);
return 0;
}