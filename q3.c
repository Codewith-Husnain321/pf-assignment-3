
#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

// 1. Allocate memory for n books
struct Book *allocateBooks(int n) {

    struct Book *books;

    books = (struct Book *)malloc(n * sizeof(struct Book));

    if (books == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    return books;
}

// 2. Input details of all books
void inputBooks(struct Book *books, int n) {

    for (int i = 0; i < n; i++) {

        printf("\nEnter details of Book %d\n", i + 1);

        printf("Enter ID: ");
        scanf("%d", &books[i].id);

        printf("Enter Title: ");
        scanf(" %99[^\n]", books[i].title);

        printf("Enter Price: ");
        scanf("%f", &books[i].price);

        printf("Enter Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

// 3. Display all books
void displayBooks(struct Book *books, int n) {

    printf("\n%-10s %-25s %-12s %-10s\n",
           "ID", "Title", "Price", "Quantity");

    for (int i = 0; i < n; i++) {

        printf("%-10d %-25s %-12.2f %-10d\n",
               books[i].id,
               books[i].title,
               books[i].price,
               books[i].quantity);
    }
}

// 4. Calculate total inventory value
float calculateTotalValue(struct Book *books, int n) {

    float total = 0;

    for (int i = 0; i < n; i++) {

        total += books[i].price * books[i].quantity;
    }

    return total;
}

// 5. Find position of most expensive book
int findMostExpensive(struct Book *books, int n) {

    int maxIndex = 0;

    for (int i = 1; i < n; i++) {

        if (books[i].price > books[maxIndex].price) {

            maxIndex = i;
        }
    }

    return maxIndex;
}

// 6. Calculate median price
float calculateMedianPrice(struct Book *books, int n) {

    // Allocate temporary array
    float *prices = (float *)malloc(n * sizeof(float));

    if (prices == NULL) {
        return -1;
    }

    // Copy prices into temporary array
    for (int i = 0; i < n; i++) {

        prices[i] = books[i].price;
    }

    // Sort prices using bubble sort
    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (prices[j] > prices[j + 1]) {

                float temp = prices[j];

                prices[j] = prices[j + 1];

                prices[j + 1] = temp;
            }
        }
    }

    float median;

    // Odd number of books
    if (n % 2 != 0) {

        median = prices[n / 2];
    }

    // Even number of books
    else {

        median = (prices[n / 2 - 1] +
                  prices[n / 2]) / 2.0;
    }

    // Release temporary memory
    free(prices);

    return median;
}

// 7. Calculate reorder cost
float calculateReorderCost(
    struct Book *books,
    int n,
    int *reorderCount
) {

    float totalCost = 0;

    *reorderCount = 0;

    printf("\nReorder Report (stock below 5):\n");

    for (int i = 0; i < n; i++) {

        if (books[i].quantity < 5) {

            int orderQuantity = 10 - books[i].quantity;

            float cost = orderQuantity *
                         books[i].price * 0.80;

            printf("%s - Order %d copies - Rs. %.2f\n",
                   books[i].title,
                   orderQuantity,
                   cost);

            totalCost += cost;

            (*reorderCount)++;
        }
    }

    return totalCost;
}

// MAIN FUNCTION
int main() {

    int n;

    // Input validation
    do {

        printf("Enter number of books: ");
        scanf("%d", &n);

        if (n <= 0) {

            printf("Invalid number! Enter a positive number.\n");
        }

    } while (n <= 0);

    // Allocate memory
    struct Book *books = allocateBooks(n);

    if (books == NULL) {

        return 1;
    }

    // Input book details
    inputBooks(books, n);

    // Display inventory
    printf("\n========== INVENTORY ==========\n");

    displayBooks(books, n);

    // Calculate total inventory value
    float total = calculateTotalValue(books, n);

    printf("\nTotal inventory value: Rs. %.2f\n", total);

    // Find most expensive book
    int index = findMostExpensive(books, n);

    printf("Most expensive book: %s (Rs. %.2f)\n",
           books[index].title,
           books[index].price);

    // Calculate median price
    float median = calculateMedianPrice(books, n);

    if (median == -1) {

        printf("Memory allocation failed for median!\n");

        free(books);

        return 1;
    }

    printf("Median price: Rs. %.2f\n", median);

    // Calculate reorder cost
    int reorderCount;

    float reorderCost = calculateReorderCost(
        books, n, &reorderCount
    );

    printf("Books to reorder: %d\n", reorderCount);

    printf("Total reorder cost: Rs. %.2f\n", reorderCost);

    // Release allocated memory
    free(books);

    return 0;
}
