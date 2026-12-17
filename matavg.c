#include <stdio.h>
void stuavg(int a[10][6]){
    int total=0;
    float avg;
    for(int i=0;i<10;i++){
        total=0;
        for(int j=0;j<6;j++){
            total += a[i][j];
        }
        avg = (float)total / 6;
        printf("Student %d average: %.2f\n", i + 1, avg);
    }
}
void subavg(int a[10][6]){
    int total=0;
    float avg=0;
    for(int j=0;j<6;j++){
        total=0;
        for(int i=0;i<10;i++){
            total += a[i][j];
        }
        avg = (float)total / 10;
        printf("Subject %d average: %.2f\n", j + 1, avg);
    }
}
void highestmark(int a[10][6]){
    int highest=a[0][0];
    for(int j=0;j<6;j++){
        for(int i=0;i<10;i++){
            if(a[i][j]>highest){
                highest=a[i][j];
            }
        }
    }
    printf("Highest mark: %d\n", highest);
}

int main(){
    int grades[10][6];
    printf("enter grades of students\n");
    for(int i=0;i<10;i++){
        printf("Enter grades for Student %d:\n", i + 1);
        for(int j=0;j<6;j++){
            scanf("%d", &grades[i][j]);
        }
    }
    stuavg(grades);
    subavg(grades);
    highestmark(grades);
    return 0;
}