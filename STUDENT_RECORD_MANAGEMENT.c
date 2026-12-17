#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<limits.h>
#define BUFFER 100

typedef struct student{
int roll;
char name[50];
char dept[50];
int mark1;
int mark2;
int mark3;
int total;
double avg;
}student;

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
if(*endptr!='\0' || value<1 || value>INT_MAX){
printf("WRONG INTEGER INPUT");
return 0;
}
*num=(int)value; 
return 1;
}

int isduplicateRoll(student* students,int index){
for(int i=0;i<index;i++){
if(students[i].roll==students[index].roll){
return 1;
}
}
return 0;
}



int inputStudents(student* students,int N){
char input[BUFFER];
char extra;

for(int i=0;i<N;i++){

if(!readline(input,BUFFER)){
return 0;
}
int fields=sscanf(input,"%d %49s %49s %d %d %d %c",&students[i].roll,students[i].name,students[i].dept,&students[i].mark1,&students[i].mark2,&students[i].mark3,&extra);
if(fields!=6){
printf("INVALID STUDENT INPUT\n");
return 0;
}

if(students[i].roll<1 || students[i].roll>99999){
printf("INVALID ROLL NUMBER\n");
return 0;
}

if(isDuplicateRoll(students,i)){
printf("DUPLICATE ROLL NUMBER\n");
return 0;
}

if(students[i].mark1<0 || students[i].mark1>100 || students[i].mark2<0 || students[i].mark2>100 || students[i].mark3<0 || students[i].mark3>100){
printf("INVALID MARKS\n");
return 0;
}
}

return 1;
}

void calculateResults(student* students,int N){
for(int i=0;i<N;i++){
students[i].total=students[i].mark1+students[i].mark2+students[i].mark3;
students[i].avg=students[i].total/3.0;
}
}

void displayStudents(student* students,int N){
printf("Student Records:\n\n");
for(int i=0;i<N;i++){
printf("%d %s %s %d %d %d %d %.2lf\n",students[i].roll,students[i].name,students[i].dept,students[i].mark1,students[i].mark2,students[i].mark3,students[i].total,students[i].avg);
}
}


double findHighestAverage(student* students,int N){
double highest=students[0].avg;
for(int i=1;i<N;i++){
if(students[i].avg>highest){
highest=students[i].avg;
}
}
return highest;
}



void displayTopStudents(student* students,int N,double highest){
printf("\nStudents with Highest Average:\n");
for(int i=0;i<N;i++){
if(students[i].avg==highest){
printf("%d %s %s %d %.2lf\n",students[i].roll,students[i].name,students[i].dept,students[i].total,students[i].avg);
}
}
}


void searchStudent(student* students,int N,int roll){
for(int i=0;i<N;i++){
if(students[i].roll==roll){
printf("\nStudent Found:\n");
printf("Roll Number: %d\n",students[i].roll);
printf("Name: %s\n",students[i].name);
printf("Department: %s\n",students[i].dept);
printf("Subject 1: %d\n",students[i].mark1);
printf("Subject 2: %d\n",students[i].mark2);
printf("Subject 3: %d\n",students[i].mark3);
printf("Total: %d\n",students[i].total);
printf("Average: %.2lf\n",students[i].avg);
return;
}
}
printf("STUDENT NOT FOUND\n");
}


//bubble sort descending order of average
student* sortByAverage(student* students,int N){
student* sortedStudents=(student*)malloc(N*sizeof(student));
if(sortedStudents==NULL){
printf("Memory allocation failed\n");
return NULL;
}

for(int i=0;i<N;i++){
sortedStudents[i]=students[i];
}

student temp;
for(int i=0;i<N-1;i++){
for(int j=0;j<N-i-1;j++){
if(sortedStudents[j].avg<sortedStudents[j+1].avg){
temp=sortedStudents[j];
sortedStudents[j]=sortedStudents[j+1];
sortedStudents[j+1]=temp;
}
}
}
return sortedStudents;
}


int main(){
int N;
if(!readint(&N)){
return 0;
}
if(N>100 || N<1){
printf("number of students out of constraints\n");
return 0;
}

student* students=(student*)malloc(N*sizeof(student));
if(students==NULL){
printf("Memory allocation failed\n");
return 1;
}

if(!inputStudents(students,N)){
free(students);
return 1;
}

calculateResults(students,N);
displayStudents(students,N);
double highest=findHighestAverage(students,N);
printf("\nHighest Average: %.2lf\n",highest);
displayTopStudents(students,N,highest);

while(1){
if(!readint(&roll)){
if(feof(stdin)){
break;
}
printf("INVALID ROLL NUMBER FORMAT\n");
continue;
}
if(roll>99999){
printf("INVALID ROLL NUMBER\n");
continue;
}
searchStudent(students,N,roll);
}

student* sortedStudents=sortByAverage(students,N);
if(sortedStudents==NULL){
free(students);
return 1;

}printf("\nRecords in Descending Order:\n\n");
displayStudents(sortedStudents,N);
free(sortedStudents);
free(students);
return 0;
}