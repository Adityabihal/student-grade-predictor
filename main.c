#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    float attendance;     // Percentage (0 - 100)
    float studyHours;     // Daily hours (0 - 12)
    float internalMarks;  // Out of 30
    float predictedScore; // Out of 100
    char grade;
};

float predictScore(float attendance, float studyHours, float internalMarks) {
    // Weighted linear model: base + attendance + study hours + internal marks
    float score = 5.0 + (0.20 * attendance) + (2.5 * studyHours) + (1.5 * internalMarks);
    if (score > 100.0) score = 100.0;
    if (score < 0.0) score = 0.0;
    return score;
}

char calculateGrade(float score) {
    if (score >= 90) return 'O';
    else if (score >= 80) return 'A';
    else if (score >= 70) return 'B';
    else if (score >= 60) return 'C';
    else if (score >= 50) return 'D';
    else return 'F';
}

void saveToFile(struct Student s) {
    FILE *fp = fopen("grades.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(fp, "Name: %s | Attendance: %.1f%% | Study Hrs: %.1f | Internal: %.1f | Predicted: %.2f | Grade: %c\n",
            s.name, s.attendance, s.studyHours, s.internalMarks, s.predictedScore, s.grade);
    fclose(fp);
}

int main() {
    struct Student s;
    int choice;

    do {
        printf("\n--- Student Grade Predictor (C) ---\n");
        printf("1. Predict New Student Grade\n");
        printf("2. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer

        if (choice == 1) {
            printf("Enter student name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';

            printf("Enter attendance percentage (0-100): ");
            scanf("%f", &s.attendance);

            printf("Enter daily study hours (0-12): ");
            scanf("%f", &s.studyHours);

            printf("Enter internal marks (0-30): ");
            scanf("%f", &s.internalMarks);

            s.predictedScore = predictScore(s.attendance, s.studyHours, s.internalMarks);
            s.grade = calculateGrade(s.predictedScore);

            printf("\nPredicted Final Score: %.2f / 100\n", s.predictedScore);
            printf("Predicted Grade: %c\n", s.grade);

            saveToFile(s);
            printf("Saved to grades.txt!\n");
        }
    } while (choice != 2);

    return 0;
}
