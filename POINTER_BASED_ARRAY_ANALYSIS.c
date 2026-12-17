#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<limits.h>
#define BUFFER 100



int readline(char *input,int size){
if(fgets(input,size,stdin)==NULL){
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

int readint(int *num){
char input[BUFFER];
char* endptr;
if(!readline(input,BUFFER)) return 0;
long value=strtol(input,&endptr,10);
if(input==endptr){
printf("NO INTEGER\n");
return 0;
}
while(isspace(*endptr)) endptr++;
if(*endptr!='\0' || value<1 || value>100000){
printf("WRONG INTEGER INPUT\n");
return 0;
}
*num=(int)value;
return 1;
}



int* alloc(int N){
int* arr=(int*)malloc(N*sizeof(int));
if(arr==NULL){
printf("MEMORY ALLOCATION FAILED\n");
return NULL;
}
return arr;
}



int readarr(int* arr,int N){
char input[BUFFER];
char* ptr;
char* endptr;
int count=0;

while(count<N){

if(!readline(input,BUFFER)){
return 0;
}
ptr=input;
while(1){
while(isspace(*ptr)) ptr++;
if(*ptr=='\0'){
break;
}
value=strtol(ptr,&endptr,10);
if(ptr==endptr || value<INT_MIN || value>INT_MAX){
printf("INVALID INTEGER INPUT\n");
return 0;
}
*(arr+count)=(int)value;
count++;

if(count==N){
while(isspace(*endptr)) endptr++;
if(*endptr!='\0'){
printf("EXTRA ELEMENTS\n");
return 0;
}
break;
}

ptr=endptr;
}
}
return 1;
}


void printarr(int* arr,int N){
for(int i=0;i<N;i++){
printf("%d ",*(arr+i));
}
printf("\n");
}


void minmax(int* arr,int N,int* min,int* max){
*min=*arr;//first element
*max=*arr;//first element
for(int i=1;i<N;i++){
if(*(arr+i)<*min){
*min=*(arr+i);
}
if(*(arr+i)>*max){
*max=*(arr+i);
}
}
}



void count(int* arr,int N,int* positive,int* negative,int* zero){
*positive=0;
*negative=0;
*zero=0;
for(int i=0;i<N;i++){
if(*(arr+i)>0){
(*positive)++;
}
else if(*(arr+i)<0){
(*negative)++;
}
else{
(*zero)++;
}
}
}

void sums(int* arr,int N,long long* evenSum,long long* oddSum){
*evenSum=0;
*oddSum=0;
for(int i=0;i<N;i++){
if(i%2==0){
*evenSum+=*(arr+i);
}
else{
*oddSum+=*(arr+i);
}
}
}

void reverse(int* arr,int N){
int* start=arr; //means start pointer (arr) array ke first element ka address ko point krra(int* start=&arr[0])
int* end=arr+N-1;  //same as (int* end=&arr[N-1])
while(start<end){
int temp=*start;
*start=*end;
*end=temp;
start++;
end--;
}
}

int main(){
int N;
int* arr=NULL;
if(!readint(&N)){
return 1;
}
arr=alloc(N);
if(arr==NULL){
return 1;
}
if(!readarr(arr,N)){
free(arr);
return 1;
}

printf("Original Array:\n");
printarr(arr,N);

int min,max;
minmax(arr,N,&min,&max);
printf("\nMinimum Element: %d\n",min);
printf("Maximum Element: %d\n",max);

int positive,negative,zero;
count(arr,N,&positive,&negative,&zero);
printf("\nPositive Count: %d\n",positive);
printf("Negative Count: %d\n",negative);
printf("Zero Count: %d\n",zero);

long long evenSum,oddSum;
sums(arr,N,&evenSum,&oddSum);
printf("\nSum at Even Positions: %lld\n",evenSum);
printf("Sum at Odd Positions: %lld\n",oddSum);

reverse(arr,N);
printf("\nReversed Array:\n");
printarr(arr,N);

free(arr);
arr=NULL;

return 0;
}
