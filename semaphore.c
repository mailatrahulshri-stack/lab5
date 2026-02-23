#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h> // for sleep

// Shared resource
int balance = 1000;

// Binary semaphore
sem_t semaphore;

// Deposit function
void* deposit(void* arg) {

    // -------- ENTRY SECTION --------
    sem_wait(&semaphore); // lock

    // -------- CRITICAL SECTION --------
    printf("Depositing 500...\n");
    //sleep(1); // simulate time-consuming operation
    balance += 500;
    printf("Balance after deposit: %d\n", balance);

    // -------- EXIT SECTION --------
    sem_post(&semaphore); // unlock

    // -------- REMAINDER SECTION --------
    return NULL;
}

// Withdraw function
void* withdraw(void* arg) {

    // -------- ENTRY SECTION --------
    sem_wait(&semaphore); // lock

    // -------- CRITICAL SECTION --------
    printf("Withdrawing 300...\n");
    //sleep(1); // simulate time-consuming operation
    balance -= 300;
    printf("Balance after withdrawal: %d\n", balance);

    // -------- EXIT SECTION --------
    sem_post(&semaphore); // unlock

    // -------- REMAINDER SECTION --------
    return NULL;
}

int main() {

    pthread_t t1, t2;

    // Initialize binary semaphore (value = 1)
    sem_init(&semaphore, 0, 1);

    // Create threads
    pthread_create(&t1, NULL, deposit, NULL);
    pthread_create(&t2, NULL, withdraw, NULL);

    // Wait for threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final Balance: %d\n", balance);

    // Destroy semaphore
    sem_destroy(&semaphore);

    return 0;
}