#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <conio.h>

#ifdef __linux__
#include <termios.h>
#include <unistd.h>
#endif


#define length_password 30
#define NAME_LENGTH 26  // 25 characters + 1 for '\0' null terminator

struct Component{
    char name[NAME_LENGTH];
    int quantity;
    float price;
    struct Component *next;
} *head_cp = NULL, *tail_cp = NULL;

/*
FUNCTION WILL USED
addComponent();
viewInventory();
viewSale();
updateComponent();
deleteComponent;
loading();
saving();
process_sale();
*/
// for add component

void addComponent();
void input_name_component(char *tempPtr, int option);
bool is_duplicate(char *tempPtr);
bool is_all_alpa(char *tempPtr);
void input_quantity_component(int *tempPtr, int option);
bool is_all_integer(char *tempPtr);
void input_price_component(float *tempPtr);
bool is_valid_price(char *tempPtr);

// convert string to upper case
void convert_string_to_upper(char *strConvert);

// for update component
void searchComponent();         // if dont have ask user to input to system , 
                                // if have ask user want to update 
void updateComponent(struct Component *nodeUpdate);         // use the input_name_component to help for invalid input user
struct Component* is_found_component(char *strSearch, struct Component *head_search);    
char option_yesORno(int case_print, char option1, char option2);



// for display
void display_option();
int input_option_display(int min_option, int max_option);

// view all component and their children function
void view_all_component(struct Component *display_head);
void print_space(int size);
void print_underScore(int size);

// delete component function 
void deleteComponent();


// clear the console 
void clear_screen();
void press_any_key_to_continue();

// saving the component to the file
void save_components_to_file(const char *filename);
void load_components_from_file(const char *filename);

// process sales
void process_sales();

struct Component* input_component_buy(struct Component *head);
void addComponent_Buy(struct Component **head_buy, struct Component **tail_buy);
float total_price(struct Component *head_buy);

void change_after_sales(struct Component *head_buy);


// for password authentication
void inputPassword(char* password);
void reload_auth(char *filename, char *user, char *pas);
void authentication();


void free_before_end_program(struct Component *head_free);

int main(){

    // have to inter the correct password and username for use
    authentication();

    int option;
    load_components_from_file("component_list.txt");
    while (1)
    {
        clear_screen();
        display_option();
        option = input_option_display(0,5);
        
        clear_screen();
        switch (option)
        {
        case 0:
            save_components_to_file("component_list.txt");
            printf("You have end the program!!!\n");
            free_before_end_program(head_cp);
            press_any_key_to_continue();
            return 0;
        case 1:
            printf("[1] ADD COMPONENT\n\n");
            addComponent();
            break;
        case 2:
            printf("[2] SEARCH COMPONENT\n\n");
            searchComponent();
            break;
        case 3:
            printf("[3] VIEW ALL COMPONENT\n\n");
            view_all_component(head_cp);
            break;                                                       
        case 4: 
            printf("[4] DELETE COMPONENT\n\n");
            deleteComponent(); 
            break;
        case 5:
            printf("[5] PROCESS SALES\n");
            process_sales();
            break;
        }
        press_any_key_to_continue();
    }
}

void free_before_end_program(struct Component *head_free){
    struct Component *current = head_free;
    while (current != NULL) {
        struct Component *next_node = current->next;
        free(current);
        current = next_node;
    }
}   

void addComponent(){
    /*
    need to check when input 
    - name is duplicate
    - name is valid space 
    - input quantity is only positive integer secure the user input is not string
    - all so the input for the positive float 
    */
    /*
    input_name_component 
    input_quantity_component
    input_price_component
    */
    struct Component* newnode = malloc(sizeof(struct Component));
    
    if (newnode == NULL)
    {
        printf("Memory allocate fail!!\n");
        return;
    }

    input_name_component(newnode->name, 1);
    input_quantity_component(&newnode->quantity,1);
    input_price_component(&newnode->price);
    newnode->next = NULL;
    if(head_cp == NULL && tail_cp == NULL){
        head_cp = tail_cp = newnode;
    }
    else{
        tail_cp->next = newnode;
        tail_cp = tail_cp -> next;
    }
}
 
bool is_all_alpa(char *tempPtr){
    for (int i = 0; tempPtr[i] != '\0'; i++)
    {
        if (!(isalpha(tempPtr[i]) || isspace(tempPtr[i])))
            return false;
    }
    
    return true;
}

bool is_duplicate(char *tempPtr){
    struct Component *current = head_cp;
    while (current != NULL)
    {
        if (!strcmp(tempPtr, current->name))
            return true;
        current = current->next;
    }
    return false;
}
void convert_string_to_upper(char *strConvert){

    int i = 0;
    while (strConvert[i] != '\0')
    {
        if (isalpha(strConvert[i]))
            strConvert[i] = toupper(strConvert[i]);
        i++;
    }
    
}


void input_name_component(char *tempPtr, int option){
    char name[NAME_LENGTH+2];    
    while(1)
    {
        if(option == 2)
            printf("Enter the name of the component want to buy: "); // use in the process sales function
        else if(option == 4)
            printf("Enter the component want to delete from the list you buy: ");          
        else
            printf("Enter the name of the component: ");
        // reset the array string
        name[0] = '\0';
        // take the input from user with space
        fgets(name, NAME_LENGTH+2, stdin);
        
        // remove the new line when the user enter
        size_t len = strlen(name);
        // printf("%d\n", len);             // just for check the process
        if (len > 0 && name[len - 1] == '\n'){
            name[len - 1] = '\0';
            len--;
        }
        else{
            while (getchar() != '\n');
        }

        convert_string_to_upper(name);

        if (option == 1 && is_duplicate(name)){     // when use this function the add the component
            printf("This component already exists in the system!\n");
            continue;
        }

        // check user is input or string is over flow
        if (len == 0)
            printf("Please input name of the component!!\n");
        else if (len >= NAME_LENGTH)
            printf("Name of the component can be at most %d characters\n", NAME_LENGTH-1);
        else if (!is_all_alpa(name))
            printf("Please input only the character!!\n");
        else{
            break;
        }
        
    }
    
    strcpy(tempPtr, name);
}

void input_quantity_component(int *tempPtr,int option){
    // data type int can store maximum number 32767
    char quantity[8];
    while (1)
    {
        if (option == 2)
            printf("Enter the amount of quantity want to buy: ");
        else if (option == 3)
            printf("Enter the new amount of quuntity want to buy: ");
        else
            printf("Enter the quantity of component: ");
        quantity[0] = '\0';

        fgets(quantity, sizeof(quantity), stdin);
        
        size_t len_quan = strlen(quantity);
        if (quantity[len_quan - 1] == '\n')
        {
            quantity[len_quan - 1] = '\0';
            len_quan--;
        }
        else{
            while (getchar() != '\n');
        }
        
        if (len_quan == 0)
            printf("Please input quantity of component!!\n");
        else if (!is_all_integer(quantity))
            printf("Please input only number!!\n");
        else {
            long value = strtol(quantity, NULL, 10);
            if (value > 32767)
                printf("This quantity value is too large. Maximum value %d\n", 32767);
            else {
                *tempPtr = atoi(quantity);
                break;
            }
        }

    }
}

bool is_all_integer(char *tempPtr){
    for (int i = 0; tempPtr[i] != '\0'; i++)
    {
        if (!isdigit(tempPtr[i]))
            return false;
    }
    return true;
}

void input_price_component(float *tempPtr){
    // maximum price 999999
    char price[8];

    while (1)
    {
        printf("Enter the price of component ($): ");
        price[0] = '\0';

        fgets(price, sizeof(price), stdin);
        
        size_t len_quan = strlen(price);

        // clear the newline or clear the character that fgets not read
        if (price[len_quan - 1] == '\n')
        {
            price[len_quan - 1] = '\0';
            len_quan--;
        }
        else{
            while (getchar() != '\n');
        }
        
        if (len_quan == 0)
            printf("Please input price of component!!\n");
        else if (!is_valid_price(price))
            printf("Please input only positive number!!\n");
        else {
            float value = strtof(price, NULL);
            if (value >= 1000000)
                printf("This price is too high, maximum price %.2f", 999999.99);
            else {
                *tempPtr = atof(price);
                break;
            }
        }

    }
}

bool is_valid_price(char *tempPtr){
    int dot_count = 0;
    for (int i = 0; tempPtr[i] != '\0'; i++) {
        if (tempPtr[i] == '.') {
            dot_count++;
            // to check this float have only 1 dot
            if (dot_count > 1)
                return false;
        } 
        else if (!isdigit(tempPtr[i]))
            return false;
    }
    return true;
}

struct Component* is_found_component(char *strSearch, struct Component *head_search){
    struct Component *current = head_search;
    while (current != NULL)
    {
        if (!strcmp(current->name,strSearch))
            return current;
        current = current -> next;
    }
    
    return NULL;
}

void searchComponent(){
    char strSearch[NAME_LENGTH];
    input_name_component(strSearch,0);
    struct Component *find_address = is_found_component(strSearch, head_cp); 
    char option;
    if (find_address != NULL){
        printf("This component have in the system.\n");
        printf("Do you want to view this component or update this component.\n");
        option = option_yesORno(6 ,'U', 'V');
        if (option == 'U'){
            updateComponent(find_address);   
        }
        else if (option == 'V'){
            printf("Name Component     : %s\n", find_address->name);
            printf("Quantity Component : %d\n", find_address->quantity);
            printf("Price Component    : %.2f\n", find_address->price);
        }
    }
    else{
        printf("This component don't have in the system!\n");
        option = option_yesORno(7, 'Y', 'N');
        if (option == 'Y')
            addComponent();
        
    }
    
}

void updateComponent(struct Component *nodeUpdate){
    char option;
    printf("Are you sure want to update %s\n", nodeUpdate->name);
    option = option_yesORno(0, 'Y', 'N');

    if (option == 'Y')
    {
        struct Component *newnode = malloc(sizeof(struct Component));
        for (int i = 1; i < 4; i++)
        {
            option = option_yesORno(i, 'Y', 'N');
            if (option == 'Y')
            {
                switch (i){
                    case 1:
                        while (1)
                        {
                            input_name_component(newnode->name, 0); 
                            if (strcmp(newnode ->name , nodeUpdate->name))
                            {

                                strcpy(nodeUpdate->name,
                                    newnode->name);
                                break;
                            }
                            printf("You enter the same name ! please change the name!\n");
                        }
                        break;
                    case 2:
                        option = option_yesORno(4, 'D', 'I');
                        while (1)
                        {
                            input_quantity_component(&newnode->quantity, 1);
                            if (option == 'I' && newnode->quantity+nodeUpdate->quantity<=32767){
                                nodeUpdate -> quantity += newnode->quantity;
                                break;
                            }
                            if(option == 'D' && nodeUpdate->quantity-newnode->quantity>0){
                                nodeUpdate -> quantity -= newnode->quantity;
                                break;
                            }
                            if (option == 'D')
                                printf("You input make the quantity is negative number!!\n");
                            else if(option == 'I')
                                printf("You input make the quantity is full, Maximum value only 32767\n");        
                        }
                        
                        break;
                    case 3:
                        while (1)
                        {
                            input_price_component(&newnode->price);
                            if (newnode->price != nodeUpdate->price)
                            {
                                nodeUpdate->price = newnode->price;
                                break;
                            }
                            printf("You input the same price , please change it!");
                        }
                        break;
                }
            }    
        }
        free(newnode);
    }
}


char option_yesORno(int case_print , char option1, char option2){
    char option[4];    
    while(1)
    {
        switch (case_print)
        {
            case 0:
                printf("Enter Y/N to make change infomation this component: ");
                break;
            case 1:
                printf("Enter Y/N to make change name this component: ");
                break;
            case 2:
                printf("Enter Y/N to make change quantity this component: ");
                break;
            case 3:
                printf("Enter Y/N to make change price this component: ");
                break;
            case 4:
                printf("Do you want to (D)ecrease or (I)ncrease: ");
                break;
            case 5:
                printf("Do you want to change price (Y/N): ");
                break;
            case 6:
                printf("Enter the option (U)pdate, (V)iew: ");
                break;
            case 7:
                printf("Do you want to add this component (Y/N): ");
                break;
            case 8:
                printf("Are you sure want to delete this component (Y/N): ");
                break;
            case 9: 
                printf("Do you want buy other component (C)ontinue, (S)top: ");
                break;
            case 10:
                printf("Do you want to make change the quantity you buy (Y/N): ");
                break;
            case 11:
                printf("Are you accpet for this buy (Y/N): ");
                break;
            case 12:
                printf("Do you want to buy other component or take some component out [(A)dd or (D)elete] : ");
                break;
            case 13:
                printf("Do you want to delete other component from the list you buy (Y/N): ");
                break;
        }
        // reset the array string
        option[0] = '\0';
        // take the input from user with space
        fgets(option, sizeof(option), stdin);
        
        // remove the new line when the user enter
        size_t len = strlen(option);
        // printf("%d\n", len);             // just for check the process
        if (len > 0 && option[len - 1] == '\n'){
            option[len - 1] = '\0';
            len--;
        }
        else{
            while (getchar() != '\n');
        }

        // check user is input or string is over flow
        if (len == 0)
            printf("Please input only option %c/%c!!\n", option1, option2);
        else if (len > 1)
            printf("Take only one characterv %c/%c\n", option1, option2);
        else if (!is_all_alpa(option))
            printf("Please input only the character!!\n");
        else if (toupper(option[0]) ==  option1 || toupper(option[0]) == option2)
            break;
    }

    return toupper(option[0]);
}

void display_option(){
    printf("OPTION MENU\n");  
    printf("[1] ADD COMPONENT\n");
    printf("[2] SEARCH COMPONENT\n");
    printf("[3] VIEW ALL COMPONENT\n");
    printf("[4] DELETE COMPONENT\n");
    printf("[5] PROCESS SALES\n");
    printf("[0] EXIT PROGRAM\n");
}

void print_space(int size){
    for (int i = 0; i < size; i++)
        printf(" ");
    
}
void print_underScore(int size){
   
    for(int i = 0; i<size; i++)
        printf("_");  
    
}

void view_all_component(struct Component *display_head){
    
    struct Component *tempPtr = display_head;;
    if (head_cp == NULL)
    {
        printf("The system don't anything!!\n");
        return;
    }
    
    for(int i = 0; i<59; i++)
        printf("_");
    printf("\n");
    printf("|");
    print_space(30);
    printf("|");
    print_space(10);
    printf("|");
    print_space(15);
    printf("|\n");
    printf("|  %s", "Name Component");
    print_space(14);
    printf("| ");
    printf("%s ", "Quantity");
    printf("|  %s",  "Price ($)");
    print_space(4);
    printf("|\n");
    printf("|");
    print_underScore(30);
    printf("|");
    print_underScore(10);
    printf("|");
    print_underScore(15);
    printf("|\n");
    
    while (tempPtr != NULL)
    {
        printf("|");
        print_space(30);
        printf("|");
        print_space(10);
        printf("|");
        print_space(15);
        printf("|\n");
        printf("|  %s", tempPtr->name);
        print_space(30-strlen(tempPtr->name)-2);
        printf("| ");
        printf("%d", tempPtr->quantity);
        if (tempPtr->quantity < 10)
            print_space(8);
        else if (tempPtr->quantity < 100)
            print_space(7);
        else if (tempPtr->quantity < 1000)
            print_space(6);
        else if (tempPtr->quantity < 10000)
            print_space(5);
        else
            print_space(4);
        printf("| %.2f$", tempPtr->price);
        if (tempPtr->price < 10)
            print_space(9);
        else if (tempPtr->price < 100)
            print_space(8);
        else if (tempPtr->price < 1000)
            print_space(7);
        else if (tempPtr->price < 10000)
            print_space(6);
        else if (tempPtr->price < 100000)
            print_space(5);
        else
            print_space(4);
        printf("|\n");
        printf("|");
        print_underScore(30);
        printf("|");
        print_underScore(10);
        printf("|");
        print_underScore(15);
        printf("|\n");
        tempPtr = tempPtr->next;
    }
}

void clear_screen(){
    #ifdef _WIN32
        system("cls");  // Windows command to clear console
    #else
        system("clear");  // Linux/macOS command
    #endif
}

void press_any_key_to_continue() {
    printf("\n\nPress any key to continue...");
    #ifdef _WIN32
        getch();  
    #else
        struct termios oldt, newt;
        tcgetattr(STDIN_FILENO, &oldt); // save old settings
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO); // disable buffering
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // restore
    #endif
}

void deleteComponent(){

    if (head_cp == NULL)
    {
        printf("The system don't have any component!!\n");
        return;
    }
    
    char strDelete[NAME_LENGTH];
    input_name_component(strDelete,0);
    struct Component *delete_address = is_found_component(strDelete, head_cp); 
    char option;
    if (delete_address != NULL){
        printf("Name Component     : %s\n", delete_address->name);
        printf("Quantity Component : %d\n", delete_address->quantity);
        printf("Price Component    : %.2f\n", delete_address->price);
        option = option_yesORno(8,'Y','N');
        if (option == 'Y'){
            if (delete_address == head_cp && delete_address == tail_cp)
                head_cp = tail_cp = NULL;           // when delete component and have only 1 component there
            else if (delete_address == head_cp)
                head_cp = delete_address->next;     // when want to delete the first component need to update head
            else if (delete_address == tail_cp){
                struct Component *current = head_cp; // delete last component
                while (current->next != tail_cp)
                    current = current->next;
                current->next = NULL;
                tail_cp = current;
            }
            else{
                struct Component *current = head_cp;                // sample case
                while (current -> next != delete_address)
                    current = current -> next;
                current->next = delete_address->next;
            }
            free(delete_address);
        }
        else{
            printf("This component is safe, It is not delete from the system!\n");
        }    
    }
    else{
        printf("This component don't have in the system!!\n");
    }
}


int input_option_display(int min_option, int max_option){
    char input_option[4];
    while (1)
    {
        printf("Enter your option: ");
        input_option[0] = '\0';

        fgets(input_option, sizeof(input_option), stdin);
        
        size_t len_input_option = strlen(input_option);
        if (input_option[len_input_option - 1] == '\n')
        {
            input_option[len_input_option - 1] = '\0';
            len_input_option--;
        }
        else{
            while (getchar() != '\n');
        }
        
        if (len_input_option == 0)
            printf("Please input the option !!\n");
        else if (!is_all_integer(input_option))
            printf("Please input only number!!\n");
        else {
            long value = strtol(input_option, NULL, 10);
            if (value >= min_option && value <= max_option)
                return atoi(input_option);
            else {
                printf("You input invalid option!\n");
                printf("Choose one from option %d to option %d\n", min_option, max_option);
            }
        }

    }
}

void save_components_to_file(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL){ 
        printf("Error opening file for save\n"); 
        return; 
    }

    struct Component *cur = head_cp;
    while (cur != NULL){
        fprintf(fp, "%s,%d,%.2f\n", cur->name, cur->quantity, cur->price);
        cur = cur->next;
    }
    fclose(fp);
}

void load_components_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    
    if (fp == NULL) 
        return; // No file to load

    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        char name[NAME_LENGTH];
        int quantity;
        float price;

        if (sscanf(line, "%25[^,],%d,%f", name, &quantity, &price) == 3) {
            struct Component *newnode = malloc(sizeof(struct Component));
            strcpy(newnode->name, name);
            newnode->quantity = quantity;
            newnode->price = price;
            newnode->next = NULL;

            if (!head_cp) head_cp = tail_cp = newnode;
            else {
                tail_cp->next = newnode;
                tail_cp = newnode;
            }
        }
    }
    fclose(fp);
}


struct Component* input_component_buy(struct Component *head){
    // this number 2 mean the option that text will print
    struct Component *component_buy = malloc(sizeof(struct Component));
    if (component_buy == NULL)
    {
        printf("Memory Allocate Fail!\n");
        return NULL;
    }
    
    component_buy->next = NULL;
    input_name_component(component_buy->name, 2);
    struct Component *address_found = is_found_component(component_buy->name, head_cp);
    if (is_found_component(component_buy->name, head) != NULL){   
        printf("This component you are already buy!\n");
        if (option_yesORno(10,'Y','N') == 'Y')
        {
            struct Component *temp = is_found_component(component_buy->name,head);
            while (1)
            {
                // to print the text that tell you make change the quantity
                input_quantity_component(&temp->quantity,3);
                if (temp->quantity <= address_found->quantity)
                    break;
                printf("Component \"%s\" have only %d in the stock!!\n", address_found->name, address_found->quantity);
            }
        }
        free(component_buy);
        return NULL;
    }
    
    if (address_found != NULL)
    {
        while (1)
        {
            input_quantity_component(&component_buy->quantity, 2);
            if (component_buy->quantity <= address_found->quantity)
                break;
            printf("Component \"%s\" have only %d in the stock!!\n", address_found->name, address_found->quantity);
        }
        component_buy->price = address_found->price;
    }
    else{
        printf("This component don't have in the stock!!\n");
        free(component_buy);
        return NULL;
    }
        
    return component_buy;
}

// pinter point to pointer point struct component 
void addComponent_Buy(struct Component **head_buy, struct Component **tail_buy){
    struct Component *node_buy;
    char option;
    while (1)
    {
        node_buy = input_component_buy(*head_buy);
        
        //  check if input component have in stock will process buy it 
        if (node_buy != NULL)
        {
            if(*head_buy == NULL && *tail_buy == NULL){
                *head_buy = *tail_buy = node_buy;
            }
            else{
                (*tail_buy)->next = node_buy;
                *tail_buy = (*tail_buy)->next;
            }
        }
        
        option = option_yesORno(9,'C','S');
        if (option == 'S')
            return;
    }    
}

float total_price(struct Component *head_buy){
    float t_price = 0;
    struct Component *temp = head_buy;
    while (temp != NULL)
    {
        t_price += temp->quantity * temp->price;
        temp = temp->next;
    }
    
    return t_price;
}

void deleteComponent_Buy(struct Component **head_buy, struct Component **tail_buy){
    char name_delete[NAME_LENGTH];
    struct Component *delete_address;
    char option;

    while (1){
       input_name_component(name_delete,4);
        delete_address = is_found_component(name_delete,*head_buy);
        if (delete_address != NULL)
        {
             if (delete_address ==  *head_buy && delete_address == *tail_buy)
                *head_buy = *tail_buy = NULL;           // when delete component and have only 1 component there
            else if (delete_address == *head_buy)
                *head_buy = delete_address->next;     // when want to delete the first component need to update head
            else if (delete_address == *tail_buy){
                struct Component *current = *head_buy; // delete last component
                while (current->next != *tail_buy)
                    current = current->next;
                current->next = NULL;
                *tail_buy = current;
            }
            else{
                struct Component *current = *head_buy;                // sample case
                while (current -> next != delete_address)
                    current = current -> next;
                current->next = delete_address->next;
            }
            free(delete_address);
        }
        else{
            printf("This component you are not buy it!\n");
        }

        option = option_yesORno(13,'Y','N');
        if (option == 'N')
            return;
    }
    
}

void change_after_sales(struct Component *head_buy){
    struct Component *temp1= head_buy, *temp2;
    while (temp1 != NULL)
    {
        temp2 = is_found_component(temp1->name,head_cp);
        temp2->quantity -= temp1->quantity;
        temp1 = temp1 -> next;
    }
}


void process_sales(){
    struct Component *head_buy = NULL, *tail_buy = NULL;
    char option;
    
    addComponent_Buy(&head_buy, &tail_buy);

    while (1)
    {
        if (head_buy == NULL){
            printf("You don't buy anything!\n");
            break;
        }

        view_all_component(head_buy);
        printf("\nTotal price:  %.2f$\n", total_price(head_buy));
        
        option = option_yesORno(11, 'Y', 'N');
        if (option=='Y'){
            break;
        }
        else{
            option = option_yesORno(12, 'A', 'D');
            if (option == 'A')
                addComponent_Buy(&head_buy, &tail_buy);
            else if (option == 'D'){
                deleteComponent_Buy(&head_buy, &tail_buy);
            }    
        }
    }
    press_any_key_to_continue();
    clear_screen();
    printf("[COMPONENT YOU BUY]\n");
    if (head_buy != NULL)
    {
        view_all_component(head_buy);
        printf("\nTotal price:  %.2f$\n", total_price(head_buy));
        change_after_sales(head_buy);
    }
    else{
        printf("You don't buy anything!\n");
    }
        
    free_before_end_program(head_buy);
}



void inputPassword(char* password) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch();

        if (ch == 13) { // Enter key
            password[i] = '\0';
            break;
        } else if (ch == 8 && i > 0) { // Backspace
            i--;
            printf("\b \b");
        } else if (i < 30 - 1) {
            password[i] = ch;
            printf("*");
            i++;
        }
    }
}

void reload_auth(char *filename, char *user, char *pas){
    FILE *text_file = fopen(filename, "rb");

    if (text_file == NULL)
    {
        printf("Can not open the file!!\n");
        exit(-1);
    }

    fread(user, length_password, 1, text_file);
    fread(pas, length_password, 1, text_file);
    
    fclose(text_file);
}

void authentication(){
    char username[length_password];
    char password[length_password];

    // Stored credentials
    char correctUsername[length_password];
    char correctPassword[length_password];

    reload_auth("mototrack.dat", correctUsername, correctPassword);

    int attempt = 3;
    while (attempt>0){
        clear_screen();
        printf("[AUTHENTICATION ONLY]\n\n");
        if (attempt != 3)
            printf("You have %d attempt!!\n", attempt);
        
        printf("Username: ");
        fgets(username, sizeof(username), stdin);
        // remove the new line when the user enter
        size_t len = strlen(username);
        // printf("%d\n", len);             // just for check the process
        if (len > 0 && username[len - 1] == '\n'){
            username[len - 1] = '\0';
            len--;
        }
        else{
            while (getchar() != '\n');
        }
        username[strcspn(username, "\n")] = 0; 

        printf("Password: ");
        inputPassword(password);

        printf("\n");

        // Check login
        if (strcmp(username, correctUsername) == 0 && strcmp(password, correctPassword) == 0) {
            printf("Login successful! Welcome, %s\n", username);
            return;
        } 
        attempt--;
    }

    printf("Incorrect username or password.\n");
    exit(0);

}



