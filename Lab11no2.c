#include <stdio.h>
#define NO_SCORE 5
#define StudentSize 10
typedef struct {
	char name[16];
	char surname[20];
	int score[NO_SCORE];
	float total;
} Student;

void readStudentData(Student *);
void findTotalScore(Student *);
float findAverage(Student);
void findLessThanTen(Student);
void saveFile(Student);
void main() {
	Student std;
    FILE *fp;
	float avg;
    for(int i=0;i<StudentSize;i++){
        readStudentData(&std);
        saveFile(std);
    }

    fp = fopen("test.dat","rb");
    while(fread(&std, sizeof(Student), 1, fp) == 1){
        findTotalScore(&std);
	    avg = findAverage(std);
	    printf("\n\nAverage score is %.2f", avg);
	    findLessThanTen(std);
    }
}
void readStudentData(Student *pStd) {
	int i;
	printf("Enter student data\n");
	printf("\tName : ");
	scanf("%s", &pStd->name);
	printf("\tSurname : ");
	scanf("%s", &pStd->surname);
	for (i=0; i<NO_SCORE; i++) {
		printf("\tScore %d : ", i+1);
		scanf("%d", &pStd->score[i]);
	}
}

void findTotalScore(Student *pStd) {
	int i;
	printf("\n\nPrint student data");
	printf("\n\t%s %s got score ", pStd->name, pStd->surname);
	pStd->total = 0.0;
	for (i=0; i<NO_SCORE; i++) {
	printf("%6d", pStd->score[i]);
	pStd->total += pStd->score[i];
	}
	printf("\n\tTotal score is %.2f", pStd->total);
}
float findAverage(Student s) {
	return(s.total/NO_SCORE);
}
void findLessThanTen(Student s) {
	int i,count=0;
    FILE *fp = fopen("test.dat","r");
	printf("\n\nScore less than 10");
	for (i=0; i<NO_SCORE; i++) {
		if (s.score[i] < 10) {
			printf("\n\tTest no.%d - %d\n", i+1, s.score[i]);
			count++;
		}
	}
	if (count==0) 
		printf(" -> None\n");
        printf("****************************\n");
}
void saveFile(Student s){
    FILE *fp = fopen("test.dat","ab");
    fwrite(&s,sizeof(Student),1,fp);
    fclose(fp);
}