/***********************************************************************
This is to certify that this project is my own work, based on my personal
efforts in studying and applying the concepts learned. I have constructed
the functions and their respective algorithms and corresponding code by
myself. The program was run, tested, and debugged by my own efforts. I
further certify that I have not copied in part or whole or otherwise
plagiarized the work of other students, persons, and/or any code generated
by generative AI tools.
Sean Kristoffer L. Sinco, DLSU ID# 12506095
***********************************************************************/

/*
Description:
This program calculates the individual share of a restaurant bill using either splitting methods:
1. Equal Split
2. Split by Items Ordered

Programmed by: Sean Kristoffer l. Sinco S21
Last modified: March 29, 2025
Version: 2
Acknowledgements: modules provided by sir Rafael Cabredo
*/

#include <stdio.h>

/*
Description:
Compute the individual share of a person based on subtotal, promo discount, service charge, and if Senior orPWD 

Precondition to work:
price >= 0
promoPercent >= 0
servicePercent >= 0

@param price subtotal of items ordered
@param promoPercent restaurant discount percentage
@param servicePercent service charge percentage
@param isSeniorPwd 1 if Senior/PWD, 0 if regular

@return computed individual share amount
*/

double calculateIndividualShare(double price, double promoPercent, double servicePercent,int isSeniorPwd)
{
    double serviceCharge = price * (servicePercent / 100.0);

    if(isSeniorPwd == 1)
    {
        return ((price / 1.12) * 0.80) + serviceCharge;
    }
    else
    {
        return (price * (1 - promoPercent / 100.0)) + serviceCharge;
    }
}

/*
Description:
Continuously asks for item prices until user enters 0 and then add all values to produce subtotal.

Precondition:
User enters numeric values

@return subtotal of items
*/
double getItemsSubtotal()
{
    double item;
    double subtotal = 0;

    printf("Enter cost of items ordered (0 to end):\n");

    scanf("%lf", &item);

    while(item != 0)
    {
        subtotal += item;

        scanf("%lf", &item);
    }

    return subtotal;
}

/*
Description:
Equal splitting of the bill among people. Allows entry of Senior/PWD item subtotals.

Precondition:
Number of people > 0

@param promoPercent restaurant discount percentage
@param servicePercent service charge percentage

@return void
*/
void processEqualSplit(double promoPercent, double servicePercent)
{
    int people;
    int seniors;
    int i;

    double totalSubtotal;
    double adjustedSubtotal = 0;
    double grandTotal;
    double eachPays;

    printf("\nNumber of people: ");
    scanf("%d", &people);

    printf("Number of Senior/PWD: ");
    scanf("%d", &seniors);

    /* get senior subtotals */
    for(i = 1; i <= seniors; i++)
    {
        double subtotal;
        double vatExempt;
        double discounted;

        printf("\n--- Senior/PWD %d ---\n", i);

        subtotal = getItemsSubtotal();

        vatExempt = subtotal / 1.12;
        discounted = vatExempt * 0.80;

        printf("Subtotal: P%.2f\n", subtotal);
        printf("> VAT Exempt: %.2f\n", vatExempt);
        printf("> 20%% discount: %.2f\n", discounted);

        adjustedSubtotal += discounted;
    }

    printf("\nEnter Total Bill Subtotal: ");
    scanf("%lf", &totalSubtotal);

    // apply promo discount to regular customers 
    adjustedSubtotal += (totalSubtotal * (1 - promoPercent/100.0)) * (people - seniors) / people;

    
    grandTotal = adjustedSubtotal + (totalSubtotal * (servicePercent / 100.0));

    eachPays = grandTotal / people;

    printf("\nAdjusted Subtotal: P%.2f\n", adjustedSubtotal);
    printf("> Service Charge: +%.2f\n", totalSubtotal * (servicePercent / 100.0));

    printf("\nGRAND TOTAL: P%.2f\n", grandTotal);
    printf("Each person pays: P%.2f\n", eachPays);
}
/*
Description:
Splitting bill based on items ordered per person.

Precondition:
Number of people > 0

@param promoPercent restaurant discount percentage
@param servicePercent service charge percentage

@return void
*/

void processItemSplit(double promoPercent,double servicePercent) // split based on items
{
    int people;
    int i;

    double grandTotal = 0;

    printf("\nNumber of people splitting: ");
    scanf("%d", &people);

    for(i = 1; i <= people; i++)
    {
        double subtotal;
        double share;
        char seniorChoice;
        int isSeniorPwd = 0;

        printf("\n--- Person %d ---\n", i);

        subtotal = getItemsSubtotal();

        printf("Subtotal: P%.2f\n", subtotal);

        printf("Is this person a Senior/PWD? (Y/N): ");
        scanf(" %c", &seniorChoice);

        if(seniorChoice == 'Y' || seniorChoice == 'y')
        {
            double vatExempt = subtotal / 1.12;
            double discounted = vatExempt * 0.80;
            double serviceCharge = subtotal * (servicePercent / 100.0);

            isSeniorPwd = 1;

            share =
                calculateIndividualShare(subtotal,promoPercent,servicePercent,isSeniorPwd);

            printf("> VAT Exempt: %.2f\n", vatExempt);
            printf("> 20%% discount: %.2f\n",
                   discounted);

            printf("> Service Charge: +%.2f\n",
                   serviceCharge);

            printf("> Share: P%.2f\n", share);
        }
        else
        {
            double promoAmount =
                subtotal * (promoPercent / 100.0);

            double serviceCharge =
                subtotal * (servicePercent / 100.0);

            share =calculateIndividualShare(subtotal,promoPercent,servicePercent,isSeniorPwd);

            printf("> Promo applied: -%.2f\n", promoAmount);

            printf("> Service Charge: +%.2f\n", serviceCharge);

            printf("> Share: P%.2f\n", share);
        }

        grandTotal += share;
    }

    printf("\nGRAND TOTAL: P%.2f\n", grandTotal);
}


int main()
{
    double promoPercent;
    double servicePercent;

    int choice;

    char repeat = 'Y';

    while(repeat == 'Y' || repeat == 'y')
    {
        printf("\n=== ULTIMATE Ambagan Bill Spliiter 2026 ===\n");

        printf("\nEnter restaurant promo discount (ex: 10%% write 10): ");
        scanf("%lf", &promoPercent);

        printf("Enter service charge (ex: 10%% write 10): ");
        scanf("%lf", &servicePercent);

        printf("\nChoose Splitting Method:\n");
        printf("1. Split Equally\n");
        printf("2. Split by Items Ordered\n");

        printf("Selection: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            processEqualSplit(
                promoPercent,
                servicePercent);
        }
        else if(choice == 2)
        {
            processItemSplit(
                promoPercent,
                servicePercent);
        }
        else
        {
            printf("Invalid option.\n");
        }

        printf("\nWould you like to repeat (Y/N)? ");
        scanf(" %c", &repeat);
    }

    return 0;
}
