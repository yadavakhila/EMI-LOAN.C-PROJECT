#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define RECORD_FILE "loan_records.txt"
#define REPORT_FILE "loan_summary.txt"

typedef struct {
    char name[80];
    double principal;
    double annualRate;
    int years;
} Loan;

static void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void readLine(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin)) {
        out[strcspn(out, "\n")] = '\0';
    } else {
        out[0] = '\0';
    }
}

static double readDouble(const char *prompt, double minValue) {
    double value;
    int ok;
    for (;;) {
        printf("%s", prompt);
        ok = scanf("%lf", &value);
        clearInput();
        if (ok == 1 && isfinite(value) && value >= minValue) return value;
        printf("Invalid input. Please enter a number greater than or equal to %.2f.\n", minValue);
    }
}

static int readInt(const char *prompt, int minValue, int maxValue) {
    int value, ok;
    for (;;) {
        printf("%s", prompt);
        ok = scanf("%d", &value);
        clearInput();
        if (ok == 1 && value >= minValue && value <= maxValue) return value;
        printf("Invalid input. Enter a whole number from %d to %d.\n", minValue, maxValue);
    }
}

static double monthlyEMI(double principal, double annualRate, int years) {
    double r = annualRate / 12.0 / 100.0;
    int months = years * 12;
    if (months <= 0) return 0.0;
    if (r == 0.0) return principal / months;
    double factor = pow(1.0 + r, months);
    return principal * r * factor / (factor - 1.0);
}

static void printLoanResult(const Loan *loan) {
    int months = loan->years * 12;
    double emi = monthlyEMI(loan->principal, loan->annualRate, loan->years);
    double total = emi * months;
    double interest = total - loan->principal;

    printf("\n------------- EMI RESULT -------------\n");
    printf("Student Name       : %s\n", loan->name);
    printf("Loan Amount        : Rs. %.2f\n", loan->principal);
    printf("Annual Interest    : %.2f%%\n", loan->annualRate);
    printf("Loan Tenure        : %d years (%d months)\n", loan->years, months);
    printf("Monthly EMI        : Rs. %.2f\n", emi);
    printf("Total Amount       : Rs. %.2f\n", total);
    printf("Total Interest     : Rs. %.2f\n", interest);
    printf("--------------------------------------\n");
}

static Loan inputLoan(void) {
    Loan loan;
    readLine("Enter Student Name           : ", loan.name, sizeof loan.name);
    if (loan.name[0] == '\0') strcpy(loan.name, "Student");
    loan.principal = readDouble("Enter Loan Amount (Rs.)      : ", 0.01);
    loan.annualRate = readDouble("Enter Annual Interest Rate(%): ", 0.0);
    loan.years = readInt("Enter Loan Tenure (Years)    : ", 1, 50);
    return loan;
}

static void emiCalculator(void) {
    printf("\n========================================\n");
    printf("       EDUCATION LOAN EMI CALCULATOR\n");
    printf("========================================\n");
    Loan loan = inputLoan();
    printLoanResult(&loan);
}

static void totalInterestCalculator(void) {
    double principal, rate, years, interest, total;
    printf("\n========================================\n");
    printf("       TOTAL INTEREST CALCULATOR\n");
    printf("     (Simple Interest Demonstration)\n");
    printf("========================================\n");
    principal = readDouble("Enter Principal Amount (Rs.) : ", 0.01);
    rate = readDouble("Enter Annual Interest Rate(%): ", 0.0);
    years = readDouble("Enter Time Period (Years)    : ", 0.0);
    interest = principal * rate * years / 100.0;
    total = principal + interest;
    printf("\nSimple Interest : Rs. %.2f\n", interest);
    printf("Total Amount    : Rs. %.2f\n", total);
    printf("\nNote: This option demonstrates simple interest.\n");
    printf("The EMI calculator uses the reducing-balance method.\n");
}

static void moratoriumCalculator(void) {
    double principal, rate, months, interest, balance;
    printf("\n========================================\n");
    printf("       MORATORIUM PERIOD CALCULATOR\n");
    printf("========================================\n");
    principal = readDouble("Enter Loan Amount (Rs.)      : ", 0.01);
    rate = readDouble("Enter Annual Interest Rate(%): ", 0.0);
    months = readDouble("Enter Moratorium (Months)    : ", 0.0);
    interest = principal * (rate / 100.0) * (months / 12.0);
    balance = principal + interest;
    printf("\nInterest during moratorium : Rs. %.2f\n", interest);
    printf("Estimated outstanding      : Rs. %.2f\n", balance);
    printf("Assumption: simple interest, no payments during moratorium.\n");
}

static void loanComparison(void) {
    Loan a, b;
    double emiA, emiB, totalA, totalB;
    printf("\n========================================\n");
    printf("             LOAN COMPARISON\n");
    printf("========================================\n");
    printf("\nEnter details for Loan Option A\n");
    a = inputLoan();
    printf("\nEnter details for Loan Option B\n");
    b = inputLoan();
    emiA = monthlyEMI(a.principal, a.annualRate, a.years);
    emiB = monthlyEMI(b.principal, b.annualRate, b.years);
    totalA = emiA * a.years * 12;
    totalB = emiB * b.years * 12;
    printf("\n--------------- COMPARISON ---------------\n");
    printf("%-22s %15s %15s\n", "Parameter", "Option A", "Option B");
    printf("%-22s %15.2f %15.2f\n", "Monthly EMI", emiA, emiB);
    printf("%-22s %15.2f %15.2f\n", "Total Payment", totalA, totalB);
    printf("%-22s %15.2f %15.2f\n", "Total Interest", totalA-a.principal, totalB-b.principal);
    if (totalA < totalB) printf("\nOption A has the lower estimated total payment.\n");
    else if (totalB < totalA) printf("\nOption B has the lower estimated total payment.\n");
    else printf("\nBoth options have the same estimated total payment.\n");
}

static void repaymentSchedule(void) {
    Loan loan;
    double balance, rate, emi, interest, principalPaid;
    int month, months;
    printf("\n========================================\n");
    printf("       MONTHLY REPAYMENT SCHEDULE\n");
    printf("========================================\n");
    loan = inputLoan();
    balance = loan.principal;
    rate = loan.annualRate / 12.0 / 100.0;
    months = loan.years * 12;
    emi = monthlyEMI(loan.principal, loan.annualRate, loan.years);
    printf("\nMonth       EMI         Interest    Principal   Balance\n");
    printf("-------------------------------------------------------------\n");
    for (month = 1; month <= months && balance > 0.005; month++) {
        interest = balance * rate;
        principalPaid = emi - interest;
        if (principalPaid > balance) principalPaid = balance;
        balance -= principalPaid;
        if (balance < 0.005) balance = 0.0;
        printf("%-5d %11.2f %11.2f %11.2f %11.2f\n",
               month, principalPaid + interest, interest, principalPaid, balance);
    }
}

static void budgetPlanner(void) {
    double income, expenses, emi, remaining;
    printf("\n========================================\n");
    printf("          STUDENT BUDGET PLANNER\n");
    printf("========================================\n");
    income = readDouble("Enter Monthly Income/Support (Rs.): ", 0.0);
    expenses = readDouble("Enter Monthly Living Expenses (Rs.): ", 0.0);
    emi = readDouble("Enter Expected Monthly EMI (Rs.)  : ", 0.0);
    remaining = income - expenses - emi;
    printf("\nMonthly Income       : Rs. %.2f\n", income);
    printf("Living Expenses     : Rs. %.2f\n", expenses);
    printf("Loan EMI             : Rs. %.2f\n", emi);
    printf("Remaining Balance    : Rs. %.2f\n", remaining);
    if (remaining < 0) printf("Budget Status        : Expenses and EMI exceed income.\n");
    else if (remaining < income * 0.10) printf("Budget Status        : Very limited remaining balance.\n");
    else printf("Budget Status        : Budget has a positive balance.\n");
}

static void saveLoanDetails(void) {
    Loan loan;
    FILE *fp;
    printf("\n========================================\n");
    printf("           SAVE LOAN DETAILS\n");
    printf("========================================\n");
    loan = inputLoan();
    fp = fopen(RECORD_FILE, "a");
    if (!fp) {
        printf("Could not open %s for writing.\n", RECORD_FILE);
        return;
    }
    fprintf(fp, "%s|%.2f|%.2f|%d\n", loan.name, loan.principal, loan.annualRate, loan.years);
    fclose(fp);
    printf("Loan details saved successfully in %s.\n", RECORD_FILE);
    printLoanResult(&loan);
}

static void viewSavedRecords(void) {
    FILE *fp = fopen(RECORD_FILE, "r");
    char line[256];
    int count = 0;
    printf("\n========================================\n");
    printf("          SAVED LOAN RECORDS\n");
    printf("========================================\n");
    if (!fp) {
        printf("No saved records found yet.\n");
        return;
    }
    while (fgets(line, sizeof line, fp)) {
        char name[80];
        double principal, rate;
        int years;
        if (sscanf(line, "%79[^|]|%lf|%lf|%d", name, &principal, &rate, &years) == 4) {
            Loan loan;
            strcpy(loan.name, name);
            loan.principal = principal;
            loan.annualRate = rate;
            loan.years = years;
            printf("\nRecord %d\n", ++count);
            printLoanResult(&loan);
        }
    }
    fclose(fp);
    if (count == 0) printf("No valid records found.\n");
}

static void summaryReport(void) {
    FILE *in = fopen(RECORD_FILE, "r");
    FILE *out;
    char line[256];
    int count = 0;
    double totalPrincipal = 0.0, totalInterest = 0.0;
    if (!in) {
        printf("\nNo saved loan records available. Use option 7 first.\n");
        return;
    }
    out = fopen(REPORT_FILE, "w");
    if (!out) {
        fclose(in);
        printf("Could not create summary report.\n");
        return;
    }
    fprintf(out, "EDUCATION LOAN SUMMARY REPORT\n");
    fprintf(out, "========================================\n");
    while (fgets(line, sizeof line, in)) {
        char name[80];
        double principal, rate, emi, interest;
        int years;
        if (sscanf(line, "%79[^|]|%lf|%lf|%d", name, &principal, &rate, &years) == 4) {
            emi = monthlyEMI(principal, rate, years);
            interest = emi * years * 12 - principal;
            fprintf(out, "Student: %s | Principal: Rs. %.2f | Rate: %.2f%% | Years: %d | EMI: Rs. %.2f | Interest: Rs. %.2f\n",
                    name, principal, rate, years, emi, interest);
            totalPrincipal += principal;
            totalInterest += interest;
            count++;
        }
    }
    fprintf(out, "----------------------------------------\n");
    fprintf(out, "Number of records: %d\n", count);
    fprintf(out, "Total principal: Rs. %.2f\n", totalPrincipal);
    fprintf(out, "Estimated total interest: Rs. %.2f\n", totalInterest);
    fclose(in);
    fclose(out);
    printf("\nSummary report generated successfully: %s\n", REPORT_FILE);
    printf("Records: %d\nTotal principal: Rs. %.2f\nEstimated total interest: Rs. %.2f\n",
           count, totalPrincipal, totalInterest);
}

static void showMenu(void) {
    printf("\n========================================\n");
    printf("       EDUCATION LOAN EMI PLANNER\n");
    printf("========================================\n\n");
    printf("1. Education Loan EMI Calculator\n");
    printf("2. Total Interest Calculator\n");
    printf("3. Moratorium Period Calculator\n");
    printf("4. Loan Comparison\n");
    printf("5. Monthly Repayment Schedule\n");
    printf("6. Student Budget Planner\n");
    printf("7. Save Loan Details\n");
    printf("8. View Saved Loan Records\n");
    printf("9. Loan Summary Report\n");
    printf("0. Exit\n");
    printf("\n========================================\n");
}

int main(void) {
    int choice;
    do {
        showMenu();
        choice = readInt("Enter your choice: ", 0, 9);
        switch (choice) {
            case 1: emiCalculator(); break;
            case 2: totalInterestCalculator(); break;
            case 3: moratoriumCalculator(); break;
            case 4: loanComparison(); break;
            case 5: repaymentSchedule(); break;
            case 6: budgetPlanner(); break;
            case 7: saveLoanDetails(); break;
            case 8: viewSavedRecords(); break;
            case 9: summaryReport(); break;
            case 0: printf("\nThank you for using Education Loan EMI Planner!\n"); break;
            default: printf("Invalid choice.\n"); break;
        }
        if (choice != 0) {
            printf("\nPress Enter to return to the main menu...");
            getchar();
        }
    } while (choice != 0);
    return 0;
}