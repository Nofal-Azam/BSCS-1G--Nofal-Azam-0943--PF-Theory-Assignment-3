#include <stdio.h>

int currentYear = 1;

int calculateRepayment(double loanAmount,
                       double annualInterestRate,
                       int yearsRemaining,
                       double fixedInstallment,
                       double extraPayment)
{
    if (yearsRemaining == 0 || loanAmount <= 0.0) {
        return 0;
    }

    double interestPaid = loanAmount * annualInterestRate;
    double totalPayment = fixedInstallment + extraPayment;
    double principalReduction = totalPayment - interestPaid;
    double remainingLoan = loanAmount - principalReduction;

    if (remainingLoan < 0)
        remainingLoan = 0;

    printf("Year %d: Initial Loan = %.4f, Interest Paid = %.2f, "
           "Installment = %.2f, Extra Payment = %.2f, "
           "Total Paid = %.2f, Remaining Loan = %.2f\n",
           currentYear, loanAmount, interestPaid,
           fixedInstallment, extraPayment,
           totalPayment, remainingLoan);

    currentYear++;

    // Ask user for extra payment each new year
    double nextExtraPayment = 0.0;
    if (remainingLoan > 0 && yearsRemaining - 1 > 0) {
        printf("Enter extra payment for next year (0 for none): ");
        scanf("%lf", &nextExtraPayment);
    }

    int future = calculateRepayment(
                    remainingLoan,
                    annualInterestRate,
                    yearsRemaining - 1,
                    fixedInstallment,
                    nextExtraPayment
                 );

    return totalPayment + future;
}

int main() {
    double loanAmount, annualRate, installment, extra;
    int years;

    printf("Enter initial loan amount: ");
    scanf("%lf", &loanAmount);

    printf("Enter annual interest rate (e.g., 0.05 for 5%%): ");
    scanf("%lf", &annualRate);

    printf("Enter number of years to simulate: ");
    scanf("%d", &years);

    printf("Enter fixed yearly installment: ");
    scanf("%lf", &installment);

    printf("Enter extra payment for Year 1 (0 for none): ");
    scanf("%lf", &extra);

    printf("\n=== Loan Repayment Trace ===\n");

    int totalRepaid = calculateRepayment(
                        loanAmount,
                        annualRate,
                        years,
                        installment,
                        extra);

    printf("\nTotal Amount Repaid: %d\n", totalRepaid);

    return 0;
}

//Recursive Case:
//The Recursive Case is:
//- yearsRemaining > 0 AND loanAmount > 0.
//It calculates the current year's payment and calls itself for the
//Repayment for Remaining Years: calculateRepayment(remainingLoan, ..., yearsRemaining - 1, ...)

//Handling Extra Yearly Payments:
//The 'extraPayment' is added to 'fixedInstallment' to form 'totalPayment'.
//The resulting lower 'remainingLoan' is passed to the next recursive call, which immediately reduces
//the interest charged in all future years, accelerating repayment