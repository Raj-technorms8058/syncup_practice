#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<ctype.h>
#include<string.h>
#define BUFFER 100
#define CMD 20

//circular linked list remember
typedef struct node{
int id;
int req;
struct node* next;
}node;

typedef struct clist{
node*head;
node*tail;
}clist;

void initializeList(clist *l){
l->head=NULL;
l->tail=NULL;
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




int listempty(clist* l){
if(l->head==NULL && l->tail==NULL) return 1;
else return 0;
}

int idFind(clist* l,int id){
if(listempty(l)){
return 0;
}
node* temp=l->head;
while(1){
if(temp->id==id) return 1;
temp=temp->next;
if(temp==l->head) break;
}
return 0;
}






int add(clist* l,int id,int req){
if(id<=0 || req<=0){
printf("INVALID USER DETAILS\n");
return 0;
}
if(idFind(l,id)){
printf("DUPLICATE PROCESS\n");
return 0;
}
node* newnode=(node*)malloc(sizeof(node));
if(newnode==NULL){
printf("MEMORY ALLOCATION FAILED\n");
return 0;
}
newnode->id=id;
newnode->req=req;
newnode->next=NULL;

if(listempty(l)){
newnode->next=newnode;
l->head=newnode;
l->tail=newnode;
return 1;
}

l->tail->next=newnode;
newnode->next=l->head;
l->tail=newnode;
return 1;
}




void removeUser(clist* l,int id){
if(listempty(l)){
printf("LIST EMPTY\n");
return;
}
if(!idFind(l,id)){
printf("ERROR: USER %d NOT FOUND\n",id);
return;
}
node* temp=l->head;
node* prev=NULL;
while(temp->id!=id){
prev=temp;
temp=temp->next;
} 

//1->2->3->4->5->6->7->1 we want to remove 6 so temp 6 and prev 5 

if(temp==l->head){ //if we want to remove 1 that is at head
if(l->head==l->tail){ //if only one node is there
l->head=NULL;
l->tail=NULL;
}
else{ //removed head
l->head=l->head->next;
l->tail->next=l->head;
}
}

//if we wnant to remove in between vala 6
else{
prev->next=temp->next;
if(temp==l->tail){ //if temp was at tail i.e tail to be removed then second alst prev is new tail 
l->tail=prev;
}
}
free(temp);
printf("Removed user %d\n",id);
}


void display(clist* l){
if(listempty(l)){
printf("Cycle is empty.\n");
return;
}
node* temp=l->head;
printf("Cycle (starting at current): ");
while(1){
printf("%d(%d)",temp->id,temp->req);
temp=temp->next;
if(temp==l->head) break;
printf(" -> ");
}
printf("\n");
}



void serve(clist* l){
if(listempty(l)){
printf("No users to serve\n");
return;
}
node* temp=l->head;
temp->req--; //bcoz we are serving its requirement once

//if all req satisfied to head ht ke aage bdh jaayega aur tail nye head ko point krega
if(temp->req==0){ 
if(l->head==l->tail){
l->head=NULL;
l->tail=NULL;
}
else{
l->head=l->head->next;
l->tail->next=l->head;
}
printf("Served user %d (0 remaining). User %d completed and removed\n",temp->id,temp->id);
free(temp);
}

//1(2)->2(3)->3(2)->1(2) if serve then newtail is temp 1(1) and newhead is old head ka next 
//if all req not satisfied some are ramining so we just make it tail
else{
printf("Served user %d (%d remaining)\n",temp->id,temp->req);
if(l->head!=l->tail){ //agar head aur tail same na ho, kyuki agar same honge to single node ka sirf req-- krke jaane denge bs 
l->tail=temp;
l->head=l->head->next;}
}
}


void freeList(clist* l){
if(listempty(l)){
return;
}
node* temp;
while(!listempty(l)){
temp=l->head;
if(l->head==l->tail){
l->head=NULL;
l->tail=NULL;
}
else{
l->head=l->head->next;
l->tail->next=l->head;
}
free(temp);
}
}


int main(){
char input[BUFFER];
char command[CMD];
int id;
int req;
char extra;

clist l;
initializeList(&l);

while(1){
int status=readline(input,BUFFER);
if(status==0){
break;
}
if(status==-1){
continue;
}

int fields=sscanf(input,"%19s %d %d %c",command,&id,&req,&extra);

if(fields<1 || fields>3){
printf("INVALID INPUT STATEMENT\n");
continue;
}

if(fields==3 && strcmp(command,"ADD")==0){
if(!add(&l,id,req)) continue;
else printf("Added user %d with %d request(s)\n",id,req);
}

else if(fields==2 && strcmp(command,"REMOVE")==0){
removeUser(&l,id);
}

else if(fields==1){
if(strcmp(command,"DISPLAY")==0){
display(&l);
}
else if(strcmp(command,"SERVE")==0){
serve(&l);
}
else if(strcmp(command,"EXIT")==0 || strcmp(command,"exit")==0){
printf("Program Terminated\n");
break;
}
else{
printf("INVALID COMMAND\n");
}
}

else{
printf("INVALID INPUT STATEMENT\n");
}
}

freeList(&l);
return 0;
}
