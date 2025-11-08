#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    float price;
};

void addBook(struct Book books[], int *count) {
    printf("\nEnter Book ID: ");
    scanf("%d", &books[*count].id);
    printf("Enter Book Title: ");
    scanf(" %[^\n]", books[*count].title);
    printf("Enter Author Name: ");
    scanf(" %[^\n]", books[*count].author);
    printf("Enter Book Price: ");
    scanf("%f", &books[*count].price);
    (*count)++;
    printf("\n✅ Book added successfully!\n");
}

void displayBooks(struct Book books[], int count) {
    if (count == 0) {
        printf("\nNo books available.\n");
        return;
    }
    printf("\n📚 Library Book Records:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("%-5s%-35s%-25s%-8s \n","ID","Title","Author","Price");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d%-35s%-25s%-8.2f \n", books[i].id, books[i].title, books[i].author, books[i].price);
    }
}

void searchBook(struct Book books[], int count) {
    int id, found = 0;
    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            printf("\n✅ Book Found:\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nPrice: %.2f\n",
                   books[i].id, books[i].title, books[i].author, books[i].price);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("\n❌ Book not found!\n");
}

void updateBook(struct Book books[], int count) {
    int id, found = 0;
    printf("\nEnter Book ID to update: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            printf("\nEnter new details:\n");
            printf("Title: ");
            scanf(" %[^\n]", books[i].title);
            printf("Author: ");
            scanf(" %[^\n]", books[i].author);
            printf("Price: ");
            scanf("%f", &books[i].price);
            printf("\n✅ Book details updated successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found)
        printf("\n❌ Book not found!\n");
}

void deleteBook(struct Book books[], int *count) {
    int id, found = 0;
    printf("\nEnter Book ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < *count; i++) {
        if (books[i].id == id) {
            for (int j = i; j < *count - 1; j++) {
                books[j] = books[j + 1];
            }
            (*count)--;
            printf("\n✅ Book deleted successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found)
        printf("\n❌ Book not found!\n");
}
void saveToFile(struct Book books[],int count){
	FILE *fp=fopen("library.txt","w");
	if(fp==NULL){
		printf("\n❌ Error opening file for writing!\n");
		return;
	}
	for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%.2f\n", books[i].id, books[i].title, books[i].author, books[i].price);
    }
    fclose(fp);
}

int loadFromFile(struct Book books[]) {
    FILE *fp = fopen("library.txt", "r");
    int count = 0;
    if (fp == NULL) {
        printf("\n⚠️ No previous records found, starting with default books.\n");
        return 0;
    }
    while (fscanf(fp, "%d,%49[^,],%49[^,],%f\n",
                  &books[count].id, books[count].title, books[count].author, &books[count].price) == 4) {
        count++;
    }
    fclose(fp);
    return count;
}
int main() {
    struct Book books[100] = {
        {101, "Let Us C", "Yashavant Kanetkar", 450.00},
        {102, "Data Structures", "Seymour Lipschutz", 520.00},
        {103, "Operating System Concepts", "Silberschatz", 650.00},
        {104, "Clean Code", "Robert C. Martin", 700.00},
        {105, "Introduction to Algorithms", "Cormen", 900.00}
    };
    int count = loadFromFile(books); // Load data from file (if exists)
    if (count == 0) count = 5; // If no file, start with default books

    int choice;
    while (1) {
        printf("\n====== 📖 LIBRARY MANAGEMENT SYSTEM ======\n");
        printf("1. Display Books\n");
        printf("2. Add Books\n");
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Delete Book\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayBooks(books, count); break;
            case 2: addBook(books, &count); saveToFile(books, count); break;
            case 3: searchBook(books, count); break;
            case 4: updateBook(books, count); saveToFile(books, count); break;
            case 5: deleteBook(books, &count); saveToFile(books, count); break;
            case 6:
                printf("\n💾 Saving data before exit...\n");
                saveToFile(books, count);
                printf("👋 Exiting the program.Bye!\n");
                exit(0);
            default:
                printf("\n❌ Invalid choice! Try again.\n");
        }
    }
    return 0;
}
/*
int main() {
    struct Book books[100]={
	{101,"Let Us C","Yashavant Kanetkar",450},
	{102,"Data Structures","Seymour Lipschutz",520},
	{103,"Operating System Concepts","Silberschatz",650},
	{104,"Clean Code","Robert C. Martin",700},
	{105,"Introduction to Algorithms","Cormen",900}
	};
	int count=5;
	int choice;

    while (1) {
        printf("\n====== 📖 LIBRARY MANAGEMENT SYSTEM ======\n");
        printf("1. Display Books\n");
        printf("2. Add Book\n");
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Delete Book\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayBooks(books, count); break;
            case 2: addBook(books, &count); break;
            case 3: searchBook(books, count); break;
            case 4: updateBook(books, count); break;
            case 5: deleteBook(books, &count); break;
            case 6:
                printf("\n👋 Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("\n❌ Invalid choice! Try again.\n");
        }
    }
    return 0;
}*/
