#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>


#define NUM_THREADS 10

int MAX;


int *matA; 
int *matB; 

int *matSumResult;
int *matDiffResult;
int *matProductResult;

#define M(p) ((int (*)[MAX])(p))

void fillMatrix(int matrix[MAX][MAX]) {
  for(int i = 0; i<MAX; i++) {
    for(int j=0; j<MAX; j++) {
      matrix[i][j] = rand()%10+1;
    }
  }
}
void printMatrix(int matrix[MAX][MAX]) {
  for(int i = 0; i<MAX; i++) {
    for(int j =0; j<MAX; j++) {
      printf("%5d", matrix[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

static void getRowRange(int threadNum, int *start, int *end) {
  *start = threadNum * MAX / NUM_THREADS;
  *end = (threadNum + 1) * MAX / NUM_THREADS;
}

void* computeSum(void*args) {

  int threadNum = *(int *)args;
  free(args);

  int (*a)[MAX] = M(matA);
  int (*b)[MAX] = M(matB);
  int (*r)[MAX] = M(matSumResult);


  int start, end;
  getRowRange(threadNum, &start, &end);
  for (int i = start; i < end; i++) {
    for (int j = 0; j <MAX; j++) {
      r[i][j] = a[i][j] + b[i][j];
    }
  }
  return NULL;
}


void* computeDiff(void* args) {
  int threadNum = *(int *)args;
  free(args);

  int (*a)[MAX] = M(matA);
  int (*b)[MAX] = M(matB);
  int (*r)[MAX] = M(matDiffResult);

  int start, end;
  getRowRange(threadNum, &start, &end);
  for (int i = start; i < end; i++) {
    for (int j =0; j < MAX; j++) {
      r[i][j] = a[i][j] - b[i][j];
    }
  }
  return NULL;
}


void* computeProduct(void*args) {
  int threadNum = *(int *)args;
  free(args);


  int (*a)[MAX] = M(matA);
  int (*b)[MAX] = M(matB);
  int (*r)[MAX] = M(matProductResult);

  int start, end;
  getRowRange(threadNum, &start, &end);
  for (int i = start; i < end; i++) {
    for (int j = 0; j < MAX; j++)  {
      int sum = 0;
      for (int k = 0; k < MAX; k++) {
        sum += a[i][k] * b[k][j];
      }
      r[i][j] = sum;
    }
  }
  return NULL;
}

int main(int argc, char *argv[]) {
  srand(time(0));


  if (argc > 1) {
    MAX = atoi(argv[1]);
  } else {
    MAX = 20;
  }
  if (MAX <= 0) {
    fprintf(stderr, "Usage: %s <matrix size>\n", argv[0]);
    return 1;
  }

  size_t bytes = sizeof(int) * MAX * MAX;
  matA = malloc(bytes);
  matB = malloc(bytes);
  matSumResult = malloc(bytes);
  matDiffResult = malloc(bytes);
  matProductResult = malloc(bytes);
  if (!matA || !matB || !matSumResult || !matDiffResult || !matProductResult) {
    fprintf(stderr, "Memory allocation failed\n");
    return 1;
  }
  fillMatrix(M(matA));
  fillMatrix(M(matB));


  printf("Matrix A;\n");
  printMatrix(M(matA));
  printf("matrix B;\n");
  printMatrix(M(matB));


  pthread_t sumThreads[NUM_THREADS];
  pthread_t diffThreads[NUM_THREADS];
  pthread_t productThreads[NUM_THREADS];


  for (int i = 0; i < NUM_THREADS; i++) {
    int *argSum = malloc(sizeof(int));
    int *argDiff = malloc (sizeof(int));
    int *argProd = malloc (sizeof(int));
    *argSum = *argDiff = *argProd = i;


    pthread_create(&sumThreads[i], NULL, computeSum, argSum);
    pthread_create(&diffThreads[i], NULL, computeDiff, argDiff);
    pthread_create(&productThreads[i], NULL, computeProduct, argProd);

  }
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(sumThreads[i], NULL);
    pthread_join(diffThreads[i], NULL);
    pthread_join(productThreads[i], NULL);
  }

  printf("Results\n");
  printf("Sum\n");
  printMatrix(M(matSumResult));
  printf("Difference:\n");
  printMatrix(M(matDiffResult))
  printf("Product:\n");
  printMatrix(M(matProductResult));

  free(matA);
  free(matB);
  free(matSumResult);
  free(matDiffResult);
  free(matProductResult);
  return 0;
}