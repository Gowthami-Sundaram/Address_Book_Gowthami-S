#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    if(addressBook->contactCount == 0)
    {
        printf("No Contacts Detalis Found");
        return;
    }
    printf("\n\t=====================CONTACT LIST=====================\t\n");
    printf("\n");
    // printf("--------------------------------------------------------------------------\n");

    printf("%-8s %-20s %-15s %35s\n","Sl.NO","Name","PhoneNumber","Email id");
    printf("-----------------------------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-8d %-20s %-15s %35s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("-----------------------------------------------------------------------------------\n");
    
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
    char temp[20];
    int count = 0;
    int res = 1;
    int i = 0;
    int flag =0;
    if(addressBook->contactCount > MAX_CONTACTS)
        {
            printf("AddresBook Is Full");
        }
	/* Define the logic to create a Contacts */
    printf("Enter The Name : ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    do
    {
        flag =0;
        printf("Enter The PhoneNumber : ");
        scanf(" %s",temp);

        if(temp[0] <= '5' || temp[0] > '9')
        {
            printf("Re-enter The PhoneNumber,Number Should Always Start From 5-9\n");
            flag = 1;
        }
        else if((strlen(temp)) != 10)
        {
            printf("Re-enter The PhoneNumber,Number Should Always Contain 10 Digits\n");
            flag = 1;
        }
        else
        {
            for(int i=0;temp[i] != '\0';i++)
            {
                if(temp[i] > '0' && temp[i] >'9')
                {
                    printf("All The Numbers Should Be Digits Only,Please Enter The Valid Digits 0-9\n");
                    flag=1;
                    break;
                }
            }
        }
       
        if(flag == 0)
        {
            for(int i =0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,temp) == 0)
                {
                    printf("Number already exist\n");
                    flag = 1;
                    break;
                }
            }

        }
        
    }while(flag == 1);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,temp);

    // scanf(" %s",addressBook->contacts[addressBook->contactCount].phone);
    // flag = 0;
    
char emaill[50];
char *at, *dot;
int alphabet;

do
{
    flag = 0;
    alphabet = 0;

    printf("Enter email: ");
    scanf("%49s", emaill);

    at = strchr(emaill, '@');
    dot = NULL;


    for(int i = 0;emaill[i] != '\0';i++)
    {
        if( !((emaill[i] >= 'a' && emaill[i] <= 'z') || (emaill[i] >= 'A' && emaill[i] <= 'Z') || (emaill[i] >= '0' && emaill[i] <= '9') || emaill[i] == '.' || emaill[i] == '_' || emaill[i] == '@'))
        {
            flag = 1;
            break;
        }
    }

    if (flag == 0)
    {
        if (at == NULL || at == emaill)
        {
            flag = 1;
        }
        // 3. Check only one @ is present
        else if (strchr(at + 1, '@') != NULL)
        {
            flag = 1;
        }
        else
        { 
        // 4. Find .com after @
        dot = strstr(at + 1, ".com");

            if (dot == NULL || strcmp(dot, ".com") != 0)
            {
                flag = 1;
            }
            else
            {
                // 5. Check at least one alphabet between @ and .com
                for (char *p = at + 1; p < dot; p++)
                {
                    if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'))
                    {
                        alphabet = 1;
                        break;
                    }
                }

                if (alphabet == 0)
                {
                    flag = 1;
                }
            }
        }
    }

    // 6. Print invalid message
    if (flag == 1)
    {
        printf("Invalid email! Try again.\n");
    }
    else
    {
        // 7. Check duplicate email
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, emaill) == 0)
            {
                printf("Email ID already exist. Try again.\n");
                flag = 1;
                break;
            }
        }
    }

} while (flag == 1);

// 8. Copy valid email into contact structure
strcpy(addressBook->contacts[addressBook->contactCount].email, emaill);
(addressBook->contactCount)++;
}
void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice, found;
    char search[50];
    char again;

    if (addressBook->contactCount == 0)
    {
        printf("No contacts available===!\n");
        return;
    }

    do
    {
        found = 0;

        printf("\n\t-------- Search Contact --------\t\n");
        printf("\n1. Search by Name\n2. Search by Phone Number\n3. Search by Email ID\n4. Back to Main Menu\n\nEnter your choice:\n");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter name: ");
                scanf(" %49[^\n]", search);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].name, search) != NULL)
                    {
                        found = 1;

                        printf("\nContact Found!\n");
                        printf("\nName  : %s", addressBook->contacts[i].name);
                        printf("\nPhone : %s", addressBook->contacts[i].phone);
                        printf("\nEmail : %s\n", addressBook->contacts[i].email);
                    }
                }
                break;

            case 2:
                printf("Enter phone number: ");
                scanf("%49s", search);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].phone, search) == 0)
                    {
                        found = 1;
                        printf("\nContact Found!\n");
                        printf("\nName  : %s", addressBook->contacts[i].name);
                        printf("\nPhone : %s", addressBook->contacts[i].phone);
                        printf("\nEmail : %s\n", addressBook->contacts[i].email);
                        break;
                    }
                }
                break;

            case 3:
                printf("Enter email ID: ");
                scanf("%49s", search);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].email, search) == 0)
                    {
                        found = 1;
                        printf("\nContact Found!\n");printf("\nContact Found!\n");
                        printf("\nName  : %s", addressBook->contacts[i].name);
                        printf("\nPhone : %s", addressBook->contacts[i].phone);
                        printf("\nEmail : %s\n", addressBook->contacts[i].email);
                        break;
                    }
                }
                break;

                
            default:
                printf("Invalid choice!\n");
                break;
        }

        if (found == 0)
        {
            printf("Contact not found! Try again.\n");
        }
        
        printf("\nDo you want to search again? (y/n): ");
        scanf(" %c", &again);

    } while(again == 'y' || again == 'Y');
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   
}
