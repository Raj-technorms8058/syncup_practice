#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<limits.h>

#define BUFFER 100

typedef struct node{
int id;
int row;
int col;
struct node* next;
}node;



typedef struct queue{
node* front;
node* rear;
int count; //kitni bhri hai 
int capacity; //total size kya hai 
}queue;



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



int read_rc(int *r,int *c){
char input[BUFFER];
char extra;
int status=readline(input,BUFFER);
if(status!=1) return status;

if(sscanf(input,"%d %d %c",r,c,&extra)!=2){
printf("Error: invalid dimensions.\n");
return 0;
}
if(*r<=0 || *c<=0 || *r>20 || *c>20){
printf("Error: invalid dimensions.\n");
return 0;
}
return 1;
}



int generate_mat(int ***mat,int r,int c){
*mat=(int**)malloc(r*sizeof(int*));
if(*mat==NULL){
printf("Error: Memory Allocation Failed.\n");
return 0;
}
for(int i=0;i<r;i++){
(*mat)[i]=(int*)malloc(c*sizeof(int));

if((*mat)[i]==NULL){
for(int j=0;j<i;j++){
free((*mat)[j]);
}
free(*mat);
*mat=NULL;
printf("Error: memory allocation failed.\n");
return 0;
}
}
return 1;
}

int read_mat(int** mat,int r,int c){
char input[BUFFER];
char* ptr;

for(int i=0;i<r;i++){
if(readline(input,BUFFER)!=1){
printf("Error: unable to read matrix row.\n");
return 0;
}
ptr=input;
int count=0;

while(count<c){
while(isspace(*ptr)) ptr++;
if(*ptr=='\0'){
printf("Error: insufficient elements.\n");
return 0;
}

if(sscanf(ptr,"%d",&mat[i][count])!=1){
printf("Error: invalid matrix element.\n");
return 0;
}

if(mat[i][count]!=0 && mat[i][count]!=-1 && mat[i][count]!=1){
printf("Error: invalid value.\n");
return 0;
}

while(*ptr!='\0' && !isspace(*ptr)) ptr++;
count++;
}

while(isspace(*ptr)) ptr++;
if(*ptr!='\0'){
printf("Error: extra elements.\n");
return 0;
}
}
return 1;
}



int read_int(int *num){
char input[BUFFER];
char* endptr;
long val;

if(readline(input,BUFFER)!=1){
printf("Error: unable to read input.\n");
return 0;
}

val=strtol(input,&endptr,10);

if(input==endptr){
printf("Error: invalid input.\n");
return 0;
}

while(isspace(*endptr)) endptr++;

if(*endptr!='\0' || val<=0 || val>INT_MAX){
printf("Error: invalid input.\n");
return 0;
}

*num=(int)val;
return 1;
}



void freeMemory(int **mat,int r,queue* q,node* parked);

int initializeParking(int ***mat,int *r,int *c){
if(!read_rc(r,c)) return 0;

if(!generate_mat(mat,*r,*c)) return 0;

if(!read_mat(*mat,*r,*c)){
freeMemory(*mat,*r,NULL,NULL);
*mat=NULL;
return 0;
}

return 1;
}


void initializeQueue(queue* q,int capacity){
q->front=NULL;
q->rear=NULL;
q->count=0;
q->capacity=capacity;
}



int enqueue(queue* q,int id){
if(q->count>=q->capacity){
printf("QUEUE FULL\n");
return 0;
}

node* newNode=(node*)malloc(sizeof(node));
if(newNode==NULL){
printf("Error: memory allocation failed.\n");
return 0;
}

newNode->id=id;
newNode->row=-1; //abtak kuchh row ya col assign nhi hai wait kregi vehicle queue mai
newNode->col=-1;
newNode->next=NULL;

if(q->front==NULL){ //if queue is empty 
q->front=newNode;
q->rear=newNode;
}
else{
q->rear->next=newNode;
q->rear=newNode;
}
q->count++;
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
q->count--;
return temp; //dequed node with its r,c=-1 and its unique id
}



int vehicleExists(queue* q,node* parked,int id){
node* temp=q->front;
while(temp!=NULL){
if(temp->id==id) return 1;
temp=temp->next;
}


temp=parked;
while(temp!=NULL){
if(temp->id==id) return 1;
temp=temp->next;
}

return 0;
}



void parkVehicle(int** mat,int r,int c,queue* q,node** parked){
if(q->front==NULL){
printf("NO VEHICLE WAITING\n");
return;
}
int row=-1,col=-1;

for(int i=0;i<r;i++){
for(int j=0;j<c;j++){
if(*(*(mat+i)+j)==0){
row=i;
col=j;
break;
}
}
if(row!=-1 && col!=-1) break;
}

if(row==-1 || col==-1){
printf("PARKING FULL\n");
return;
}

node* vehicle=dequeue(q);
if(vehicle==NULL) return;
*(*(mat+row)+col)=1; //parked in matrix
vehicle->row=row;
vehicle->col=col;
//park the vehicle in park list
vehicle->next=*parked;
*parked=vehicle;
printf("Vehicle %d parked at (%d,%d)\n",vehicle->id,row,col);
}



void exitVehicle(int** mat,int r,int c,int id,node** parked){
node* temp=*parked;
node* prev=NULL;
while(temp!=NULL){
if(temp->id==id) break;
prev=temp;
temp=temp->next;
}

if(temp==NULL){
printf("VEHICLE NOT FOUND\n");
return;
}

int row=temp->row;
int col=temp->col;
*(*(mat+row)+col)=0; //isko ese bhi likh skta hu: mat[row][col]=0;
//0 krdene ka mtlb ab vo position khali hai parking hetu

//ab hme ise parking list me se bhi htana hai 
if(prev==NULL){
*parked=temp->next;
}
else{
prev->next=temp->next;
}
printf("vehicle %d exited from (%d,%d).\n",id,row,col);
free(temp);
}



void blockSlot(int** mat,int r,int c,int row,int col){
if(row<0 || row>=r || col<0 || col>=c){
printf("INVALID SLOT\n");
return;
}

if(*(*(mat+row)+col)==1){
printf("SLOT OCCUPIED\n");
return;
}

if(*(*(mat+row)+col)==-1){
printf("SLOT ALREADY BLOCKED\n");
return;
}

*(*(mat+row)+col)=-1;
printf("Slot (%d,%d) blocked\n",row,col);
}



void displayParking(int** mat,int r,int c){
printf("\nParking Lot:\n");
for(int i=0;i<r;i++){
for(int j=0;j<c;j++){
printf("%d",*(*(mat+i)+j));
if(j<c-1) printf(" ");
}
printf("\n");
}
}



void displayQueue(queue* q){
printf("\nWaiting Queue:\n");

if(q->front==NULL){
printf("EMPTY\n");
return;
}

node* temp=q->front;
while(temp!=NULL){
printf("%d",temp->id);
if(temp->next!=NULL) printf(" ");
temp=temp->next;
}
printf("\n");
}



void freeMemory(int **mat,int r,queue* q,node* parked){
//Pehle matrix free krenge
if(mat!=NULL){
for(int i=0;i<r;i++){
free(mat[i]);
}
free(mat);
}

//ab queue free krenge
if(q!=NULL){
node* temp=q->front;
while(temp!=NULL){
node* next=temp->next;
free(temp);
temp=next;
}
q->front=NULL;
q->rear=NULL;
q->count=0;
}

//an parking list free krenge
while(parked!=NULL){
node* temp=parked;
parked=parked->next;
free(temp);
}
}



int main(){
char input[BUFFER];

//starting me hi hme row and cols read krne hai
int r,c;
int **mat=NULL;

if(!initializeParking(&mat,&r,&c)) return 0;

//noew let us read the queue size
int q;
if(!read_int(&q)){
freeMemory(mat,r,NULL,NULL);
return 0;
}
//make a queue
queue waitQ;
initializeQueue(&waitQ,q);

node* parked=NULL; // ye un nodes ki list ka head hai jo park ho chuke hai unke vehicle id, row no. and col no. rkehta hai 

//nowwe read number of commands
int n;
if(!read_int(&n)){
freeMemory(mat,r,&waitQ,parked);
return 0;
}

//now start reading each command and working as it says
for(int i=0;i<n;i++){
char command[BUFFER];
int id;
int row,col;
char extra;

if(readline(input,BUFFER)!=1){
printf("ERROR: INVALID COMMAND\n");
continue;
}

int fields=sscanf(input,"%99s %d %d %c",command,&row,&col,&extra);

if(fields==2){
if(strcmp(command,"ENQUEUE")==0){
id=row;
if(!vehicleExists(&waitQ,parked,id)){
if(enqueue(&waitQ,id)){
printf("Vehicle %d added to queue\n",id);
}
}
}
else if(strcmp(command,"EXIT")==0){
id=row;
exitVehicle(mat,r,c,id,&parked);
}
else{
printf("Error: invalid command.\n");
}
}

else if(fields==3){
if(strcmp(command,"BLOCK")==0){
blockSlot(mat,r,c,row,col);
}
else{
printf("Error: invalid command.\n");
}
}

else if(fields==1){
if(strcmp(command,"PARK")==0){
parkVehicle(mat,r,c,&waitQ,&parked);
}
else if(strcmp(command,"DISPLAY")==0){
displayParking(mat,r,c);
}
else if(strcmp(command,"WAITING")==0){
displayQueue(&waitQ);
}
else{
printf("Error: invalid command.\n");
}
}

else{
printf("Error: invalid command format.\n");
}

}//end of for loop and all commands executed

freeMemory(mat,r,&waitQ,parked);
return 0;
}
