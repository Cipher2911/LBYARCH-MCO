#include <stdio.h> 
#include <stdlib.h> 
#include <windows.h> 
#include <math.h> 

extern void saxpy_asm(int n, float A, float* X, float* Y, float* Z); 

void saxpy_c(int n, float A, float* X, float* Y, float* Z){
    for(int i = 0; i < n; i++){
        Z[i] = A * X[i] + Y[i]; 
    }
}

void initialize_vectors(int n, float** X, float** Y, float** Z_c, float** Z_asm) {
    *X = (float*)malloc(n * sizeof(float));
    *Y = (float*)malloc(n * sizeof(float));
    *Z_c = (float*)malloc(n * sizeof(float));
    *Z_asm = (float*)malloc(n * sizeof(float));

    if (*X == NULL || *Y == NULL || *Z_c == NULL || *Z_asm == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for (int i = 0; i < n; i++) {
        (*X)[i] = (float)(rand() % 100) / 10.0f;
        (*Y)[i] = (float)(rand() % 100) / 10.0f;
        (*Z_c)[i] = 0.0f;
        (*Z_asm)[i] = 0.0f;
    }
}

int check_corrections(int n, float* Z_c, float* Z_asm) {
    for (int i = 0; i < n; i++) {
        if (fabs(Z_c[i] - Z_asm[i]) > 1e-4) {
            return 0; 
        }
    }
    return 1; 
}

int main() {
    int sizes[] = { 1 << 20, 1 << 24, 1 << 28 }; 
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int runs = 30;
    float A = 2.0f;

    LARGE_INTEGER frequency;
    LARGE_INTEGER start, end;
    QueryPerformanceFrequency(&frequency);

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        printf("Testing Vector Size: n = %d\n", n);
        
        float *X, *Y, *Z_c, *Z_asm;
        initialize_vectors(n, &X, &Y, &Z_c, &Z_asm);

        double total_time_c = 0.0;
        double total_time_asm = 0.0;

        for (int r = 0; r < runs; r++) {
            QueryPerformanceCounter(&start);
            saxpy_c(n, A, X, Y, Z_c);
            QueryPerformanceCounter(&end);
            total_time_c += (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
        }
        double avg_time_c = total_time_c / runs;

        for (int r = 0; r < runs; r++) {
            QueryPerformanceCounter(&start);
            saxpy_asm(n, A, X, Y, Z_asm);
            QueryPerformanceCounter(&end);
            total_time_asm += (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
        }
        double avg_time_asm = total_time_asm / runs;

        int is_correct = check_corrections(n, Z_c, Z_asm);
        printf("Correctness Check: %s\n", is_correct ? "PASSED" : "FAILED");

        printf("Average Execution Time (C):       %.6f seconds\n", avg_time_c);
        printf("Average Execution Time (x86-64):  %.6f seconds\n", avg_time_asm);

        printf("\nFirst 10 elements of Z (C version):\n");
        for (int i = 0; i < 10; i++) printf("%.2f ", Z_c[i]);
        
        printf("\n\nFirst 10 elements of Z (x86-64 version):\n");
        for (int i = 0; i < 10; i++) printf("%.2f ", Z_asm[i]);
        printf("\n\n");

        free(X); free(Y); free(Z_c); free(Z_asm);
    }

    return 0;
}