#include <stdio.h>

double calculateRepayment(double loan, double interestrate, int years, double installment) {

    if (loan <= 0 || years == 0) {
        printf("Loan fully repaid.\n");
        return 0;
    }

    loan = loan + (loan * interestrate / 100.0);  

    double remaining = loan - installment;
    if (remaining < 0) remaining = 0;

    printf("Year %d: Remaining loan = %.2f\n", years, remaining);

    return installment + calculateRepayment(remaining, interestrate, years - 1, installment);
}

int main() {
    double loan = 100000;
    double interest = 5;
    int years = 3;
    double installment = 35000;

    double total = calculateRepayment(loan, interest, years, installment);

    printf("\nTotal repayment: %.2f\n", total);

    return 0;
}

