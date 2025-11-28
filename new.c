#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct{
	char name[50];
	int idItem;
	int qty;
	char unit[50];
	int status;
}Materials;

int inputIntegerNoSpace(char *label) {
    char buffer[50];
    int valid;

    do {
        valid = 1;

        printf("%s", label);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        if (buffer[0] == '\0') {
            printf("Empty input not allowed!\n");
            valid = 0;
            continue;
        }

       
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ' ') {
                printf("Space is not allowed!\n");
                valid = 0;
                break;
            }
        }

        
        for (int i = 0; buffer[i] != '\0' && valid; i++) {
            if (buffer[i] < '0' || buffer[i] > '9') {
                printf("Numbers only!\n");
                valid = 0;
                break;
            }
        }

    } while (!valid);

    return atoi(buffer);
}

void creatNewMaterial(Materials *list, int *count) {
    int newAmount;
    newAmount=inputIntegerNoSpace("\nEnter number of material you want to add: ");

    for (int i = 0; i < newAmount; i++) {
        Materials material;
        material.idItem = *count + i + 1;

        printf("Material no.%d:\n",*count + i + 1);

        do {
            printf("Enter name of material: ");
            fgets(material.name, sizeof(material.name), stdin);
            material.name[strcspn(material.name, "\n")] = 0;
            if (material.name[0] == '\0' || material.name[0] == ' ')
                printf("Please enter again.\n");
        } while (material.name[0] == '\0' || material.name[0] == ' ');

        do {
            printf("Enter unit of material: ");
            fgets(material.unit, sizeof(material.unit), stdin);
            material.unit[strcspn(material.unit, "\n")] = 0;
            if (material.unit[0] == '\0' || material.unit[0] == ' ')
                printf("Please enter again.\n");
        } while (material.unit[0] == '\0' || material.unit[0] == ' ');

        material.qty = inputIntegerNoSpace("Enter numbers of material: ");

        material.status = inputIntegerNoSpace("Enter status(0 or 1): ");

        list[*count + i] = material;
    }

    *count += newAmount;
    printf("Success!\n");
}

void updateExistedMaterial(Materials *list, int *count){
	 int id;
	 int check;
    printf("Enter id of material you want to update: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < *count; i++) {
        if (list[i].idItem == id) {
            Materials temp = list[i];
            
		do{
			printf("Enter new name of material: ");
			fgets(temp.name, sizeof(temp.name), stdin);
			temp.name[strcspn(temp.name, "\n")]=0;
			if(temp.name[0] == '\0' || temp.name[0] == ' '){
				printf("Please enter again.\n");
			}
		} while(temp.name[0] == '\0' || temp.name[0] == ' ');
		
        do{
			printf("Enter new unit of material: ");
			fgets(temp.unit, sizeof(temp.unit), stdin);
			temp.unit[strcspn(temp.unit, "\n")]=0;
			if(temp.unit[0] == '\0' || temp.unit[0] == ' '){
				printf("Please enter again.\n");
			}
		} while(temp.unit[0] == '\0' || temp.unit[0] == ' ');
		
			temp.qty = inputIntegerNoSpace("Enter new quantity of material: ");
            temp.status = inputIntegerNoSpace("Enter new status of material: ");
		

            list[i] = temp;
            printf("Material with id %d updated successfully!\n", id);
            return;
        }
    }
    printf("Can't find material with id %d\n", id);
}

void managementStatus(Materials *list, int *count){
	int idSearch;
	int found=0;
	idSearch=inputIntegerNoSpace("Enter id you want to update status: ");

	for(int i=0; i<*count;i++){
		if(idSearch == list[i].idItem){
			found =1 ;
			printf("Update your status: ");
			scanf("%d", &list[i].status);
			printf("Update success!");
			break;
		}
		
	}
	if(found==0){
		printf("Can't find id");
	}
}

int searchMaterialById(Materials *list, int *count){
    char nameSearch[50];
    int found = 0;
		
    int idSearch;
    printf("Enter id of material: ");
    scanf("%d", &idSearch);
    while (getchar() != '\n'); 

    for (int i = 0; i < *count; i++) {
        int matchId = (list[i].idItem == idSearch);
        if (matchId) {
            printf("|Id:%d|Name:%s|Amount:%d|Unit:%s|Status:%d|\n",
            list[i].idItem,list[i].name,list[i].qty,list[i].unit,list[i].status);
            found = 1;                             


            break;
        }
    }

    if (found==0) {
        printf("Can't find material.\n");
    }

    return found;
}

int searchMaterialByName(Materials *list, int *count){
    char nameSearch[50];
    int found = 0;

    printf("Enter name of material: ");
    fgets(nameSearch, sizeof(nameSearch), stdin);
    nameSearch[strcspn(nameSearch, "\n")] = 0;

    for (int i = 0; i < *count; i++) {

       
        if (strstr(list[i].name, nameSearch) != NULL) {
            printf("|Id:%d|Name:%s|Amount:%d|Unit:%s|Status:%d|\n",
                list[i].idItem, list[i].name, list[i].qty, list[i].unit, list[i].status);
            found = 1;
        }
    }

    if (!found) {
        printf("Can't find material.\n");
    }

    return found;
}

void printList(Materials *list, int *count){
    if (*count == 0) {
        printf("No materials to display.\n");
        return;
    }

    int itemsPerPage = 5;   
    int totalPages = (*count + itemsPerPage - 1) / itemsPerPage;
    int currentPage = 1;
    char choice;

    while (1) {
        int start = (currentPage - 1) * itemsPerPage;
        int end = start + itemsPerPage;
        if (end > *count) end = *count;

        printf("\n========== PAGE %d / %d ==========\n", currentPage, totalPages);

        for (int i = start; i < end; i++) {
            printf("|Id:%d|Name:%s|Amount:%d|Unit:%s|Status:%d|\n",
                list[i].idItem, list[i].name, list[i].qty, list[i].unit, list[i].status);
        }

        printf("\n(n) Next page   (p) Previous page   (e) Exit\n");
        printf("Enter choice: ");
        scanf(" %c", &choice); 
        while (getchar() != '\n');

        if (choice == 'n' || choice == 'N') {
            if (currentPage < totalPages) {
			currentPage++;
			}else{
			 printf("You're already at the last page.\n");
			 }
        }else if (choice == 'p' || choice == 'P') {
            if (currentPage > 1){
            	currentPage--;
			} 
            else{
            	printf("You're already at the first page.\n");
			} 
        }else if (choice == 'e' || choice == 'E') {
            break;
        }else {
            printf("Invalid choice!\n");
        }
    }
}



void sortByName(Materials *list, int *count){
    for(int i=0;i<*count-1;i++){
        for(int j=i+1;j<*count;j++){
            if(strcmp(list[i].name, list[j].name) > 0){
                Materials tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }
}

void sortByQty(Materials *list, int *count){
    for(int i=0;i<*count-1;i++){
        for(int j=i+1;j<*count;j++){
            if(list[i].qty >list[j].qty){
                Materials tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }
}



void initSampleData(Materials *list, int *count) {
    list[0].idItem=1;
    strcpy(list[0].name, "But chi");
    strcpy(list[0].unit, "Cai");
    list[0].qty = 50;
    list[0].status = 1;

    list[1].idItem=2;
    strcpy(list[1].name, "Giay A4");
    strcpy(list[1].unit, "Ram");
    list[1].qty = 100;
    list[1].status = 1;

    list[2].idItem=3;
    strcpy(list[2].name, "But bi xanh");
    strcpy(list[2].unit, "Cai");
    list[2].qty = 75;
    list[2].status = 1;

    list[3].idItem=4;
    strcpy(list[3].name, "Thuoc ke 30cm");
    strcpy(list[3].unit, "Cai");
    list[3].qty = 20;
    list[3].status = 1;

    list[4].idItem=5;
    strcpy(list[4].name, "Keo dan");
    strcpy(list[4].unit, "Chai");
    list[4].qty = 30;
    list[4].status = 1;

    list[5].idItem=6;
    strcpy(list[5].name, "Vo ghi chu");
    strcpy(list[5].unit, "Quyen");
    list[5].qty = 45;
    list[5].status = 1;

    list[6].idItem=7;
    strcpy(list[6].name, "Bat dao");
    strcpy(list[6].unit, "Cai");
    list[6].qty = 15;
    list[6].status = 0;

    list[7].idItem=8;
    strcpy(list[7].name, "Keo ban");
    strcpy(list[7].unit, "Cuon");
    list[7].qty = 60;
    list[7].status = 1;

    list[8].idItem=9;
    strcpy(list[8].name, "Bang dinh");
    strcpy(list[8].unit, "Hop");
    list[8].qty = 25;
    list[8].status = 1;

    list[9].idItem=10;
    strcpy(list[9].name, "Binh sua");
    strcpy(list[9].unit, "Chai");
    list[9].qty = 10;
    list[9].status = 0;

    *count = 10;
}

int main(){
	Materials list[100];
    int count = 0;
    int autoId = 1;
    int choice;
    int choiceMini;
    initSampleData(list, &count);
    while(1){
    	printf("\n========================");
    	printf("\n||________MENU________||");
    	printf("\n|| 1.Add new material ||");
    	printf("\n|| 2.Update material  ||");
    	printf("\n|| 3.Manage status    ||");
    	printf("\n|| 4.Search material  ||");
    	printf("\n|| 5.List             ||");
    	printf("\n|| 6.Sort             ||");
    	printf("\n========================");
    	choice =inputIntegerNoSpace("\nEnter your choice: ");
    	
    	switch(choice){
    		case 1:
    			creatNewMaterial(list, &count);
    			break;
    		case 2:
    			updateExistedMaterial(list, &count);
    			break;
			case 3:
				managementStatus(list, &count);
    			break;
			case 4:
				choiceMini = inputIntegerNoSpace("\nYou want to search by name(1) or by id(2)?: ");
				switch(choiceMini){
					case 1:
						searchMaterialByName(list, &count);
						break;
					case 2:
						searchMaterialById(list, &count);
						break;	
				}
				
    			break;
			case 5:
				printList(list, &count);
    			break;
    		case 6:
    			choiceMini = inputIntegerNoSpace("\nYou want to sort by name(1) or by qty(2)?: ");
				 switch(choiceMini){
					case 1:
						sortByName(list, &count);
						break;
					case 2:
						sortByQty(list, &count);
						break;	
				}
				break;	
			default:
				printf("Please enter again");
				break;					
		}
	}
	
	


	
	return 0;
}