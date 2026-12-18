
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<ctype.h>
#include<string.h>
#define BUFFER 100

typedef struct process{
int pid;
int at;
int bt;
int rt;
int ct;
int tat;
int wt;
int start;
}process;

typedef struct node{
int pindex;
struct node* next;
}node;

typedef struct queue{
node* front;
node* rear;
}queue;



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

int readint(int *num){
char input[BUFFER];
char* endptr;
if(!readline(input,BUFFER)) return 0;
long value=strtol(input,&endptr,10);
if(input==endptr){
printf("ERROR: No. of operations invalid.");
return 0;
}
while(isspace((unsigned char)*endptr)) endptr++;
if(*endptr!='\0' || value<1 || value>200){
printf("ERROR: INVALID INPUT FOR NUMBER OF OPERATIONS\n");
return 0;
}
*num=(int)value;
return 1;
}




int search(process* arr,int pid,int idx){
for(int i=0;i<idx;i++){
if(arr[i].pid==pid){
return 1;//yes duplicate found
}
}
return 0; // no duplicate its unique
}



void sortByArrival(process* arr,int N){
for(int i=0;i<N-1;i++){
for(int j=0;j<N-i-1;j++){
if(arr[j].at>arr[j+1].at){
process temp=arr[j];
arr[j]=arr[j+1];
arr[j+1]=temp;
}
}
}
}


void initializeQueue(queue* q){
q->front=NULL;
q->rear=NULL;
}

int isEmpty(queue* q){
return q->front==NULL;
}


int enqueue(queue* readyQ,int pindex){
node* newnode=(node*)malloc(sizeof(node));
if(newnode==NULL){
return 0;
}
newnode->pindex=pindex;
newnode->next=NULL;
if(isEmpty(readyQ)){
readyQ->front=newnode;
readyQ->rear=newnode;
}
else{
readyQ->rear->next=newnode;
readyQ->rear=newnode;
}
return 1;
}

int dequeue(queue* readyQ){
if(isEmpty(readyQ)){
return -1;
}
node* temp=readyQ->front;
int pindex=temp->pindex;
readyQ->front=readyQ->front->next;
if(readyQ->front==NULL){
readyQ->rear=NULL;
}
free(temp);
return pindex;
}


void freeQueue(queue* readyQ){
while(!isEmpty(readyQ)){
dequeue(readyQ);
}
}


int simulateRoundRobin(process* arr,int N,int Q,int* idleTime){

queue readyQ;
initializeQueue(&readyQ);

//visited array to see konsa process readyQ me insert ho chuka aur konsa nhi
int visited[N];
for(int i=0;i<N;i++){
visited[i]=0;
}

int completed=0; //no. of completed process
int currtime=0; //current cpu time
*idleTime=0; //total idle time dega cpu ka

//jbtk saare process complete na ho jaaye tbtk chlega

while(completed<N){ 

//check krenge process arrive hua hai current cpu time se pehle ya current cpu time pr aur pehle queue me nhi aaya to dalenge use ready krenge
//maan le p1 ka at=0, p2 ka at=5 aur current CPU time 0 hai
//to p1 readyQ me insert hoga aur p2 abhi insert nhi hoga kyunki uska aT=5 hai
//jab current CPU time 5 hoga tab P2 readyQ me insert ho jayega

for(int i=0;i<N;i++){
if(arr[i].at<=currtime && !visited[i]){

if(!enqueue(&readyQ,i)){ //queue me dal diya
freeQueue(&readyQ);
return 0;
}
visited[i]=1; //queue me gya to visited done
}

}


//agar current CPU time tk koi bhi process readyQ me nhi aaya to CPU idle rhega aur next process ke arrival time tk wait krega
//maan le current CPU time 2 hai aur next process ka arrival time 5 hai
//toh CPU 2 se 5 tk idle rhega, yani 3 seconds idle time hoga

if(isEmpty(&readyQ)){ //agar ready queue empty hai

for(int i=0;i<N;i++){
if(!visited[i]){ //next unvisited process dhundenge
*idleTime+=arr[i].at-currtime; //cpu ka idle time calculate krenge
currtime=arr[i].at; //cpu time ko next process ke arrival time pr le jayenge
break;
}
}

continue;  // //while loop ki next iteration start krenge taki nye arrived process readyQ me insert ho sake
}


//ab tk hmne processes ko readQ me insert kiya tha ab CPU un processes ko execute krega

int pindex=dequeue(&readyQ); 

//agar process pehli baar execute ho rha hai
if(arr[pindex].start==-1){ 
arr[pindex].start=currtime; 
}

int timeSlice=arr[pindex].rt;  //process ko kitna time chaiye remaining khtm hone ke liye

if(timeSlice>Q){ 
timeSlice=Q; //manle 4 sec chaiye lekin quanta 3 ka hai to 3 milega kyuki min milta dono me se
}

currtime+=timeSlice; //cpu chl gya itna
arr[pindex].rt -= timeSlice;  //bcha kitna ab us process ka


//execution ke dauran naye aaye processes check krenge
for(int i=0;i<N;i++){
if(arr[i].at<=currtime && !visited[i]){
if(!enqueue(&readyQ,i)){
freeQueue(&readyQ);
return 0;
}
visited[i]=1; //naye process ko ready queue me insert kr diya
}
}

if(arr[pindex].rt>0){ //agar process abhi complete nhi hua
if(!enqueue(&readyQ,pindex)){ //toh wapas ready queue me insert krenge
freeQueue(&readyQ);
return 0;
}
}

else{ //agar process complete ho gya
arr[pindex].ct=currtime; //completion time store krenge
completed++; //completed processes ki count increase krenge
}

}//ye while ka end hai

freeQueue(&readyQ);
return 1;
}


//tat=ct-at
//wt=tat-bt

void calculateTatWt(process* arr,int N){
for(int i=0;i<N;i++){
arr[i].tat=arr[i].ct-arr[i].at;
arr[i].wt=arr[i].tat-arr[i].bt;
}
}


void sortByPID(process* arr,int N){
for(int i=0;i<N-1;i++){
for(int j=0;j<N-i-1;j++){
if(arr[j].pid>arr[j+1].pid){
process temp=arr[j];
arr[j]=arr[j+1];
arr[j+1]=temp;
}
}
}
}


void displayResults(process* arr,int N,int idleTime){
float totalTAT=0;
float totalWT=0;
sortByPID(arr,N);
printf("PID | AT | BT | CT | TAT | WT | START\n");
for(int i=0;i<N;i++){
printf("%d | %d | %d | %d | %d | %d | %d\n",arr[i].pid,arr[i].at,arr[i].bt,arr[i].ct,arr[i].tat,arr[i].wt,arr[i].start);
totalTAT+=arr[i].tat;
totalWT+=arr[i].wt;
}
printf("Average Turnaround Time: %.2f\n",totalTAT/N);
printf("Average Waiting Time: %.2f\n",totalWT/N);
printf("CPU Idle Time: %d\n",idleTime);
}


int main(){
char input[BUFFER];
int Q;
int N;

//read Q timequanta and N number of processes
if(!readint(&Q) || Q>100){
printf("ERROR: INVALID TIME QUANTA\n");
return 1;
}
if(!readint(&N) || N>50){
printf("INVALID PROCESS COUNT\n");
return 1;
}


//make a dynamic array of processes
process* arr=NULL;
arr=(process*)malloc(N*sizeof(process));
if(arr==NULL){
printf("MEMORY ALLOCATION FAILED\n");
return 1;
}


//read all processes and initialize their values
for(int i=0;i<N;i++){
if(!readline(input,BUFFER)){
printf("INVALID INPUT\n");
free(arr);
return 1;
}

int pid,at,bt;
char extra;
int fields=sscanf(input,"%d %d %d %c",&pid,&at,&bt,&extra);

if(fields!=3){
printf("INVALID INPUT STATEMENT\n");
free(arr);
return 1;
}

if(pid<=0 || at<0 || bt<1){
printf("INVALID PROCESS DETAILS\n");
free(arr);
return 1;
}

if(search(arr,pid,i)){
printf("DUPLICATE PROCESS ID\n");
free(arr);
return 1;
}
arr[i].pid=pid;
arr[i].at=at;
arr[i].bt=bt;
arr[i].rt=bt;
arr[i].ct=0;
arr[i].tat=0;
arr[i].wt=0;
arr[i].start=-1;
}


//after entering in array we will sort it according to its at
sortByArrival(arr,N);

int idleTime;
if(!simulateRoundRobin(arr,N,Q,&idleTime)){
printf("MEMORY ALLOCATION FAILED\n");
free(arr);
return 1;
}

calculateTatWt(arr,N);
displayResults(arr,N,idleTime);

free(arr);
return 0;
}
