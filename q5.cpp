#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <error.h>

#define DEFAULT_CAP 4
#define RESIZE_FACTOR 2

typedef struct {
    char **lines;       
    int line_count;          
    int buffer_cap;       
} EditorState;

void quick_memory_note();
EditorState* init_editor();
void cleanup(EditorState *state);
void check_alloc(const void *ptr, const char *task);
char* get_input_line();
void grow_buffer(EditorState *state);
void optimize_memory(EditorState *state);
void add_line(EditorState *state, int idx, const char *text);
void delete_line(EditorState *state, int idx);
void show_buffer(const EditorState *state);
void save_to_file(const EditorState *state, const char *fname);
void load_from_file(EditorState *state, const char *fname);
void run_test_suite(EditorState *state);


void quick_memory_note() {
    printf("\n--- Memory Note ---\n");
    printf("DMA used for efficiency:\n");
    printf("1. Pointer Array (char**): Dynamically sized using realloc.\n");
    printf("2. Line Data (char*): Each string allocated exactly strlen+1 bytes.\n");
    printf("=> Minimal waste for any file size/line length.\n");
    printf("-------------------\n\n");
}

void check_alloc(const void *ptr, const char *task) {
    if (ptr == NULL) {
        error(EXIT_FAILURE, 0, "FATAL: Failed Malloc/Realloc during %s.", task); 
    }
}

EditorState* init_editor() {
    EditorState *state = (EditorState*)malloc(sizeof(EditorState));
    check_alloc(state, "State structure");

    state->buffer_cap = DEFAULT_CAP;
    state->line_count = 0;
    
    state->lines = (char**)malloc(state->buffer_cap * sizeof(char*));
    check_alloc(state->lines, "Line pointer array");

    return state;
}

char* get_input_line() {
    char *input_line = NULL;
    size_t len = 0;
    ssize_t read_bytes;

    printf("Input text: ");
    read_bytes = getline(&input_line, &len, stdin);

    if (read_bytes == -1) {
        free(input_line);
        return NULL;
    }

    if (read_bytes > 0 && input_line[read_bytes - 1] == '\n') {
        input_line[read_bytes - 1] = '\0';
        read_bytes--;
    }

    char *final_line = (char*)malloc(read_bytes + 1);
    check_alloc(final_line, "Exact line string");

    if (read_bytes > 0) {
        strcpy(final_line, input_line);
    } else {
        final_line[0] = '\0';
    }
    
    free(input_line); 

    return final_line;
}

void grow_buffer(EditorState *state) {
    int new_cap = state->buffer_cap * RESIZE_FACTOR;
    char **new_lines = (char**)realloc(state->lines, new_cap * sizeof(char*));
    
    check_alloc(new_lines, "Buffer array resize");

    state->lines = new_lines;
    state->buffer_cap = new_cap;

    printf("Buffer resize triggered. New Cap: %d.\n", state->buffer_cap);
}

void optimize_memory(EditorState *state) {
    if (state->line_count < state->buffer_cap && state->line_count > 0) {
        int target_cap = state->line_count;

        char **new_lines = (char**)realloc(state->lines, target_cap * sizeof(char*));
        
        if (new_lines != NULL) {
            int old_cap = state->buffer_cap;
            state->lines = new_lines;
            state->buffer_cap = target_cap;
            printf("Shrank buffer. Cap: %d -> %d.\n", old_cap, state->buffer_cap);
        } else {
             fprintf(stderr, "Warning: Shrink failed. Keeping Cap: %d.\n", state->buffer_cap);
        }
    } else {
         printf("Optimize: No change needed (Count %d / Cap %d).\n", state->line_count, state->buffer_cap);
    }
}

void add_line(EditorState *state, int idx, const char *text) {
    if (idx < 0 || idx > state->line_count) {
        fprintf(stderr, "Err: Invalid index %d. Must be 0 to %d.\n", idx, state->line_count);
        return;
    }

    if (state->line_count == state->buffer_cap) {
        grow_buffer(state);
    }

    size_t len = strlen(text);
    char *new_line = (char*)malloc(len + 1);
    check_alloc(new_line, "New line string");

    strcpy(new_line, text);

    if (idx < state->line_count) {
        memmove(&state->lines[idx + 1], &state->lines[idx], 
                (state->line_count - idx) * sizeof(char*));
    }
    
    state->lines[idx] = new_line;
    state->line_count++;

    printf("Line added @ %d.\n", idx);
}

void delete_line(EditorState *state, int idx) {
    if (idx < 0 || idx >= state->line_count) {
        fprintf(stderr, "Err: Invalid index %d. Must be 0 to %d.\n", idx, state->line_count - 1);
        return;
    }

    free(state->lines[idx]);

    if (idx < state->line_count - 1) {
        memmove(&state->lines[idx], &state->lines[idx + 1], 
                (state->line_count - 1 - idx) * sizeof(char*));
    }

    state->line_count--;

    printf("Line removed @ %d. Count: %d\n", idx, state->line_count);
}

void show_buffer(const EditorState *state) {
    printf("\n--- Buffer View (Lines:%d / Cap:%d) ---\n", state->line_count, state->buffer_cap);
    if (state->line_count == 0) {
        printf("[Empty]\n");
    } else {
        for (int i = 0; i < state->line_count; i++) {
            printf("%4d | [%p] -> %s\n", i, (void*)state->lines[i], state->lines[i]);
        }
    }
    printf("----------------------------------------\n");
}

void cleanup(EditorState *state) {
    if (!state) return;

    for (int i = 0; i < state->line_count; i++) {
        free(state->lines[i]);
    }

    free(state->lines);

    free(state);

    printf("All memory cleanup complete.\n");
}

void save_to_file(const EditorState *state, const char *fname) {
    FILE *file = fopen(fname, "w");
    if (file == NULL) {
        fprintf(stderr, "Err: Could not save to '%s'.\n", fname);
        return;
    }

    fprintf(file, "%d\n", state->line_count);
    
    for (int i = 0; i < state->line_count; i++) {
        fprintf(file, "%s\n", state->lines[i]);
    }

    fclose(file);
    printf("File saved to '%s'. Lines: %d.\n", fname, state->line_count);
}

void load_from_file(EditorState *state, const char *fname) {
    for (int i = 0; i < state->line_count; i++) {
        free(state->lines[i]);
    }
    state->line_count = 0; 

    FILE *file = fopen(fname, "r");
    if (file == NULL) {
        fprintf(stderr, "Err: Could not load from '%s'.\n", fname);
        return;
    }

    printf("Loading file '%s'...\n", fname);

    int c;
    while ((c = fgetc(file)) != '\n' && c != EOF); 
    
    char *line_buf = NULL;
    size_t buf_len = 0;
    ssize_t bytes_read;

    while ((bytes_read = getline(&line_buf, &buf_len, file)) != -1) {
        if (bytes_read > 0 && line_buf[bytes_read - 1] == '\n') {
            line_buf[bytes_read - 1] = '\0';
            bytes_read--;
        }
        
        char *line_copy = (char*)malloc(bytes_read + 1);
        check_alloc(line_copy, "Line memory during file load");
        
        strcpy(line_copy, line_buf);
        
        // Use add_line to append and handle potential internal array expansion
        add_line(state, state->line_count, line_copy);
        
        free(line_copy); 
    }
    
    free(line_buf);
    
    fclose(file);
    
    optimize_memory(state); 
    printf("Finished loading. Lines: %d.\n", state->line_count);
}


void run_test_suite(EditorState *state) {
    printf("\n============================================\n");
    printf("      Minimal Line-Based Editor Test\n");
    printf("============================================\n");
    
    // --- 1. Initial Additions (Testing Capacity Growth) ---
    printf("\n--- 1. Initial Additions (Cap: %d) ---\n", state->buffer_cap);
    add_line(state, 0, "First line: Project setup."); 
    add_line(state, 1, "Second line: Core structs defined."); 
    add_line(state, 2, "Third line: Memory checks implemented."); 
    add_line(state, 3, "Fourth line: Initial buffer is full."); 
    add_line(state, 4, "Fifth line: Should trigger a buffer resize!"); 
    show_buffer(state);
    
    // --- 2. Insertion and Deletion ---
    printf("\n--- 2. Insert/Delete Testing (Pointer Shifting) ---\n");
    add_line(state, 0, "NEW: File header added."); 
    add_line(state, 3, "TEMP: Mid-document note."); 
    delete_line(state, 6); // Delete "Fourth line..."
    delete_line(state, 0); // Delete "NEW: File header..."
    show_buffer(state);
    
    // --- 3. Memory Optimization ---
    printf("\n--- 3. Optimize Memory (ShrinkToFit) ---\n");
    optimize_memory(state);
    show_buffer(state);

    // --- 4. File I/O and Stress Test ---
    const char *test_file = "dev_scratchpad.txt";
    printf("\n--- 4a. Save to File ---\n");
    save_to_file(state, test_file);

    // Prepare a new state for loading
    EditorState *loaded_state = init_editor(); 
    load_from_file(loaded_state, test_file);
    show_buffer(loaded_state);

    printf("\n--- 4b. Stress Test (Long Line) ---\n");
    add_line(loaded_state, loaded_state->line_count, "Shortest line.");
    add_line(loaded_state, loaded_state->line_count, "This line is intentionally extended beyond typical length to aggressively test the dynamic memory allocation feature, proving that the char* allocation for this specific string is precise and avoids any internal fragmentation—a necessary check for lightweight systems like ours.");
    show_buffer(loaded_state);

    // --- 5. Cleanup ---
    printf("\n--- 5. Cleanup ---\n");
    cleanup(loaded_state);
}


int main() {
    
    quick_memory_note();

    EditorState *state = init_editor();

    run_test_suite(state);
    
    cleanup(state);

    return 0;
}
