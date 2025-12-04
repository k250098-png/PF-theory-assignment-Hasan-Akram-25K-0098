#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct book {
    int book_id;
    int popularity_score;
    long long last_access_counter;
} book;

book *shelf = NULL; 
int current_size = 0;
int capacity = 0;
long long global_access_counter = 0; 

int find_book_index(int id) {
    for (int i = 0; i < current_size; i++) {
        if (shelf[i].book_id == id) {
            return i;
        }
    }
    return -1;
}

int find_lru_index() {
    long long min_counter = shelf[0].last_access_counter;
    int lru_index = 0;
    
    for (int i = 1; i < current_size; i++) {
        if (shelf[i].last_access_counter < min_counter) {
            min_counter = shelf[i].last_access_counter;
            lru_index = i;
        }
    }
    return lru_index;
}

void add_book(int id, int score) {
    int index = find_book_index(id);
    
    global_access_counter++; 
    
    if (index != -1) {
        shelf[index].popularity_score = score;
        shelf[index].last_access_counter = global_access_counter;
        return;
    }
    
    if (current_size == capacity) {
        int lru_index = find_lru_index();
        
        shelf[lru_index].book_id = id;
        shelf[lru_index].popularity_score = score;
        shelf[lru_index].last_access_counter = global_access_counter;
        
    } else {
        shelf[current_size].book_id = id;
        shelf[current_size].popularity_score = score;
        shelf[current_size].last_access_counter = global_access_counter;
        current_size++; 
    }
}

int access_book(int id) {
    int index = find_book_index(id);
    
    if (index != -1) {
        global_access_counter++;
        shelf[index].last_access_counter = global_access_counter;
        return shelf[index].popularity_score;
    }
    
    return -1;
}

int main() {
    int q;
    
    printf("--- Input Setup ---\n");
    printf("Enter capacity and Q (number of operations), separated by a space (e.g., 2 5): ");
    
    scanf("%d %d", &capacity, &q);

    if (capacity <= 0) {
        if (capacity < 0) capacity = 0;
    }
    
    if (capacity > 0) {
        shelf = (book *)malloc(capacity * sizeof(book));
    }
    
    printf("\n--- Start Operations ---\n");
    
    for (int i = 0; i < q; i++) {
        char operation[5];
        
        
        printf("Operation %d of %d (e.g., ADD 101 50 or ACCESS 101): ", i + 1, q);
        
        scanf("%4s", operation);
        
        if (strcmp(operation, "ADD") == 0) {
            int id, score;
          
            scanf("%d %d", &id, &score);
            if (capacity > 0) {
                add_book(id, score);
            }
        } else if (strcmp(operation, "ACCESS") == 0) {
            int id;
          
            scanf("%d", &id);
            
            int result = access_book(id);
            
           
            printf("Result: %d\n", result);
        } else {
          
            int c;
            while ((c = getchar()) != '\n' && c != EOF); 
        }
    }
    
    printf("\n--- Operations Complete ---\n");
    
    if (shelf != NULL) {
        free(shelf);
    }
    
    return 0;
}
