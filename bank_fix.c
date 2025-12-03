#include<stdio.h>
#include<string.h>
#include<time.h>
#include<ctype.h>
#include<stdlib.h>
#define MAX_ACC 100
#define MAX_TRANS 1000
typedef struct{
	char transId[20];
	char senderId[20];
	char receiverId[20];
	double amount;
	char type[10];
	char date[20];
} Transaction;

typedef struct{
	char accountId[20];
	char fullname[50];
	char phone[15];
	double balance;
	int status;
} Account;

Account accounts[MAX_ACC]; 
Transaction transactions[MAX_TRANS]; 
int no_accounts = 0; 
int no_trans = 0; 
int next_transId = 1; 

//===================================hàm phụ====================================


void clear_buffer(){
	while(getchar() != '\n'){
	}
}
char read_char(){
	char c;
	scanf("%c", &c);
	clear_buffer();
	return c;
}

int read_int(){
	char str[50];
	fgets(str, sizeof(str), stdin);
	return atoi(str);
}

double read_double(){
	char str[50];
	fgets(str, sizeof(str), stdin);
	return atof(str);
}

void read_str(char name[], int size){
	fgets(name, size, stdin);
	size_t len = strlen(name);
	if(len > 0 && name[len - 1] == '\n'){
		name[len - 1] = '\0';
	}
}

void clear_screen(){
	system("cls");
}

void press_key_to_continue(){
	printf("An phim ENTER de tiep tuc....");
	char str[50];
	read_str(str, sizeof(str));
}

int read_choice(char prompt[], char warn[]){ 
	int choice;
	while(1){
		printf("%s", prompt);
		choice = read_int();
		
		if(choice == 0)
			printf("%s\n", warn);
		else break;
	}
	
	return choice;
}
//=========================== hàm phụ ======================


//============================ case 1 =======================
int validate_account(Account a){
	if(strlen(a.accountId) == 0){
		return 0;
	}
	
	for(int i = 0; i < no_accounts; i++){
		if(strcmp(a.accountId, accounts[i].accountId) == 0){
			return 0;
		}
	}
	
	if(strlen(a.fullname) == 0){
		return 0;
	}
	
	if(strlen(a.phone) == 0){
		return 0;
	}
	return 1;
}
int add_account(Account a){ 
	if(validate_account(a) == 0){
		printf("Loi xac thuc du lieu.\n");
		return 0;	
	}
	
	if(no_accounts == MAX_ACC){
		printf("Mang day.\n");
		return 0;
	}
	
	accounts[no_accounts] = a;
	no_accounts++;
	return 1;
}

void handle_case_1(){
	Account acc;
	printf("============ NHAP THONG TIN CHO TAI KHOAN ===========\n");
	printf("ID: "); read_str(acc.accountId, sizeof(acc.accountId));	
	printf("Ho Va Ten: "); read_str(acc.fullname, sizeof(acc.fullname));	
	printf("SDT: "); read_str(acc.phone, sizeof(acc.phone));
	acc.balance = 0;
	acc.status = 1;
	
	if(add_account(acc) == 1){
		printf("Them tai khoan thanh cong.\n");
	}
}

//======================================== case 1 ============================================


//======================================== case 2 ============================================

int update_account(char accountId[], char fullname[], char phone[]){
	int idx_found = -1;
	for(int i = 0; i < no_accounts; i++){
		if(strcmp(accounts[i].accountId, accountId) == 0){
			idx_found = i;
		}
	}
	
	if(idx_found == -1){
		printf("Khong tim thay tai khoan.\n");
		return 0;
	}
	
	for(int i = 0; i < no_accounts; i++){
		if(strcmp(accounts[i].phone, phone) == 0){
			printf("Thong tin khong hop le.\n");
			return 0;
		}
	}
	
	if(strlen(fullname) == 0 || strlen(phone) == 0){
		return 0;
	}
	
	strcpy(accounts[idx_found].fullname, fullname);
	strcpy(accounts[idx_found].phone, phone);
	return 1;
}

void handle_case_2(){
	char accountId[20];
	char fullname[50];
	char phone[15];
	printf("Nhap ID cua tai khoan can cap nhat: ");
	read_str(accountId, sizeof(accountId));
	
	printf("Nhap ho va ten: ");
	read_str(fullname, sizeof(fullname));
	
	printf("Nhap SDT: ");
	read_str(phone, sizeof(phone));
	
	int result = update_account(accountId, fullname, phone);
	if(result == 1){
		printf("Cap nhat thanh cong.\n");
	}
}
//============================================= case 2 ============================================


//============================================= case 3 ============================================

int update_account_status(char accountId[]){
	for(int i = 0; i < no_accounts; i++){
		if(strcmp(accounts[i].accountId, accountId) == 0){
			accounts[i].status = 0;
			return 1; 
		}
	}
	printf("Loi khong tim thay tai khoan.\n");
	return 0;
}

void handle_case_3(){
	char accountId[20];
	
	printf("Nhap ID cua tai khoan can quan ly: ");
	read_str(accountId, sizeof(accountId));
	
	int result = update_account_status(accountId);
	if(result == 1){
		printf("Da cap nhat trang thai thanh cong.\n");
	}
}

//==================================case 3 =================================


//==================================case 4 =================================



//============================ tìm bằng tên ========================================
void get_first_name(char fullname[], char firstname[]){
	// Lay ten (first name) tu ho va ten (full name)
	int n = strlen(fullname);
	int j = n - 1;

	while(j >= 0 && fullname[j] == ' '){
		j--;
	} 
	int end = j;
	int i = end;
	while(i >= 0 && fullname[i] != ' '){
	i--;	   
	} 
	int start = i + 1;
	
	int len = end - start + 1;
	strncpy(firstname, fullname + start, len);
	
	firstname[len] = '\0';	
}

void get_lowercase(char src[], char dest[]){
	
	strcpy(dest, src);
	for(int i = 0; i < strlen(dest); i++){
		dest[i] = tolower(dest[i]); 
	}
}


void print_line(int size, char ch){
	for( int i = 0; i < size; i++){
		printf("%c", ch);
	}
	printf("\n");
}


///====================moi========

void print_found_accounts(int acc_idx[], int size) {
  
    print_line(142, '=');
    printf("| %-20s| %-50s| %-20s| %-20s| %-20s |\n", "ID", "Ho va ten", "SDT", "So du", "Trang thai");
    print_line(142, '=');
    for(int i = 0; i < size; i++) {
        int index = acc_idx[i]; 
        Account a = accounts[index];

        char status[20];
        if(a.status == 1) strcpy(status, "Hoat dong");
        else strcpy(status, "Bi khoa");
        printf("| %-20s| %-50s| %-20s| %-20.2lf| %-20s |\n", 
            a.accountId, a.fullname, a.phone, a.balance, status);
        
        if(i == size - 1) 
            print_line(142, '=');
        else
            print_line(142, '-');


    }
}


int find_account_by_ID(char accountId[], int results[]){
    
    for(int i = 0; i < no_accounts; i++) {
        if(strcmp(accounts[i].accountId, accountId) == 0) {
            results[0] = i;
            return 1;
        }
    }

    return 0;
}


int find_account_by_name(char name[], int results[]) {
   

	if(strlen(name) == 0) return 0; 

    char name_lower[50];

    get_lowercase(name, name_lower);

    int size = 0;

    for(int i = 0; i < no_accounts; i++) {
        char firstname[50];
        char firstname_lower[50];

        get_first_name(accounts[i].fullname, firstname);
        get_lowercase(firstname, firstname_lower);
        if(strstr(firstname_lower, name_lower) != NULL) {
            results[size] = i; // add i vao cuoi mang results
            size++; // tang kich thuoc cua mang results len 1
        }
    }

    return size; // tra ve so account tim duoc = kich thuoc cua mang results
}

void handle_case_4() {
    char accountId[20];
    char name[50];
    int results[MAX_ACC];
    int size;

    printf("  1. Tim tai khoan theo ID.\n");
    printf("  2. Tim tai khoan theo ten.\n");
    int choice = read_choice("  Lua chon phuong phap tim kiem: ", "  Lua chon khong phu hop.");
    if(choice == 1) {

        printf("  Nhap vao ID: ");
        read_str(accountId, sizeof(accountId));
        size = find_account_by_ID(accountId, results);

    } else if(choice == 2) {
        printf("  Nhap vao ten: ");
        read_str(name, sizeof(name));
        size = find_account_by_name(name, results);
    } else {
        printf("  Lua chon khong hop le.\n");
        return;
    }

    if(size == 0) {
        printf("  Khong co ket qua phu hop.\n");
    } else {
        printf("  Da tim thay %d tai khoan:\n", size);
        print_found_accounts(results, size);
    }
}

////=============moi


//====================== case 4 ==============================	
 



//============================== case 5==========================

void print_account_table(int index, int no_lines){
	

	print_line(142, '=');
	printf("| %-20s| %-50s| %-20s| %-20s| %-20s |\n","ID", "Ho va Ten", "SDT", "So du", "Trang thai");
	print_line(142, '=');
	for(int i = index; i < no_accounts && i < index + no_lines; i++){///
		Account a = accounts[i];
		char status[20];
		if(a.status == 1) strcpy(status, "Hoat Dong");
		else strcpy(status, "Bi Khoa");
		printf("| %-20s| %-50s| %-20s| %-20.2lf| %-20s |\n"
		,a.accountId, a.fullname, a.phone, a.balance, status);
		
		if(i == no_accounts - 1 || i == index + no_lines - 1){
		
			print_line(142, '=');
		}else 
			print_line(142, '-');
	}
}

void handle_case_5(){
	if(no_accounts == 0){
		printf("Khong co tai khoan nao trong he thong.\n");
		return;
	}
	int page;	
	int no_lines;
	printf("Ban muon xem trang so may?: ");
	page = read_int();
	
	printf("So luong tai khoan can hien thi trong 1 trang: ");
	no_lines = read_int();
	
	if(no_lines <= 0){
		printf("Loi du lieu khong hop le.\n");
		return;
	}
	
	int no_pages =  no_accounts / no_lines; //
	if(no_accounts % no_lines  > 0 ) no_pages += 1;
	
	if(page < 1 || page > no_pages){
		printf("Loi du lieu khong hop le.\n");
		return;
	}
	
	printf("Tong so trang: %d, thong tin tai khoan trang thu %d: \n", no_pages, page);//
	print_account_table((page - 1) * no_lines, no_lines);

	char choice;
	while(1){
		while(1){
			printf("Ban muon hien thi tiep (c/k) ? ");
			choice = read_char();
			if(choice != 'c' && choice != 'C' && choice != 'k' && choice != 'K'){
				printf("Lua chon khong hop le.\n\n");
			}else{
				if(choice == 'c' || choice == 'C') break;
				else return;
			}
		}
		
		printf("\n");
		printf("Ban muon xem trang thu may?: ");
		page = read_int();
		if(page < 1 || page > no_pages){
			printf("Loi du lieu khong hop le.\n\n");
		}else{
			printf("Tong so trang: %d, thong tin tai khoan trang thu %d: \n", no_pages, page);//
			print_account_table((page -1) * no_lines, no_lines);////
		}
	}

}


//======================================= case 5 ================================


//======================================= case 6 ================================
//giamr dan

void sort_by_name(){ 
	for(int i = 0; i < no_accounts - 1; i++){
		for(int j = 0; j < no_accounts - 1 - i; j++){
			
			char firstname_1[50];
			char firstname_2[50];
			
			get_first_name(accounts[j].fullname, firstname_1);
			get_first_name(accounts[j + 1].fullname, firstname_2);
			
			char firstname_1_lower[50];
			char firstname_2_lower[50];
			
			get_lowercase(firstname_1, firstname_1_lower);
			get_lowercase(firstname_2, firstname_2_lower);
			
			if(strcmp(firstname_1_lower, firstname_2_lower) > 0){
				Account tmp = accounts[j + 1];
				accounts[j + 1] = accounts[j];
				accounts[j] =  tmp;
			}
		}
	}
}

void sort_by_balance(){
	for(int i = 0; i < no_accounts - 1; i++){
		for(int j = 0; j < no_accounts - 1 - i; j++){
			if(accounts[j].balance < accounts[j + 1].balance){
				Account tmp = accounts[j + 1];
				accounts[j + 1] = accounts[j];
				accounts[j] =  tmp;
			}
		}
	}
}

void handle_case_6(){
	int choice;
	printf("  1. Sap xep theo so du giam dan.\n");
	printf("  2. Sap xep theo ten (A - Z).\n");
	choice = read_choice("  Lua chon phuong phap sap xep: ", "  Lua chon khong phu hop.");

	if(choice != 1 && choice != 2){
		printf("  Lua chon khong hop le.\n");
		return;
	}
	if(no_accounts == 0){
		printf("  Khong co du lieu can sap xep.\n");
		return;
	}
	if(choice == 1){
		sort_by_balance();
	}else{
		sort_by_name();
	} 
	printf("  Da sap xep xong.\n");
}

//============================================ case 6 ================================


//============================================ case 7 ================================
void get_current_datetime(char datetime_str[]){
	time_t t = time(NULL);
	struct tm *now = localtime(&t);
	strftime(datetime_str, 20, "%d/%m/%Y %H:%M:%S", now);
}


void get_next_transId(char str[]) { 
	sprintf(str, "%d", next_transId);
    next_transId++;
}


void transfer() {
    Transaction tr;//
    
    printf("  Nhap vao thong tin cho giao dich \"chuyen tien\": \n");
    printf("  Ma tai khoan nguoi gui: "); read_str(tr.senderId, sizeof(tr.senderId));
    printf("  Ma tai khoan nguoi nhan: "); read_str(tr.receiverId, sizeof(tr.receiverId));
    printf("  So tien chuyen: "); tr.amount = read_double();
    strcpy(tr.type, "Transfer");
    get_current_datetime(tr.date);

    if(strcmp(tr.senderId, tr.receiverId) == 0) {
        printf("  Khong the chuyen tien cho cung mot tai khoan.\n");
        return;
    }

    int sender_index = -1, receiver_index = -1;
    for(int i = 0; i < no_accounts; i++) {
        if(strcmp(accounts[i].accountId, tr.senderId) == 0) {
            sender_index = i;
        }

        if(strcmp(accounts[i].accountId, tr.receiverId) == 0) {
            receiver_index = i;
        }
    }

    if(sender_index == -1) {
        printf("  Tai khoan gui khong ton tai.\n");
        return;
    }

    if(receiver_index == -1) {
        printf("  Tai khoan nhan khong ton tai.\n");
        return;
    }

    if(accounts[sender_index].status == 0) {
        printf("  Tai khoan gui bi khoa.\n");
        return;
    }

    if(accounts[receiver_index].status == 0) {
        printf("  Tai khoan nhan bi khoa.\n");
        return;
    }

    if(tr.amount <= 0) {
        printf("  So tien chuyen phai > 0.\n");
        return;
    }

    if(tr.amount > accounts[sender_index].balance) {
        printf("  So du cua tai khoan chuyen khong du.\n");
        return;
    }

    accounts[sender_index].balance -= tr.amount;
    accounts[receiver_index].balance += tr.amount;

    get_next_transId(tr.transId);
    transactions[no_trans] = tr;
    no_trans++;

    printf("  Da chuyen khoan thanh cong.\n");

}

void deposit(){
    Transaction tr;
    
    printf("  Nhap vao thong tin cho giao dich \"gui tien\": \n");
    strcpy(tr.senderId, "");
    printf("  Nhap ma tai khoan de gui tien: "); read_str(tr.receiverId, sizeof(tr.receiverId));
    printf("  So tien gui: "); tr.amount = read_double();
    strcpy(tr.type, "Deposit");
    get_current_datetime(tr.date);

    int receiver_index = -1;
    for(int i = 0; i < no_accounts; i++) {
        if(strcmp(accounts[i].accountId, tr.receiverId) == 0) {
            receiver_index = i;
            break;
        }
    }

    if(receiver_index == -1) {
        printf("  Tai khoan nhan khong ton tai.\n");
        return;
    }

    if(accounts[receiver_index].status == 0) {
        printf("  Tai khoan nhan bi khoa.\n");
        return;
    }

    if(tr.amount <= 0) {
        printf("  So tien gui phai > 0.\n");
        return;
    }
    get_next_transId(tr.transId);
    accounts[receiver_index].balance += tr.amount;
    transactions[no_trans] = tr;
    no_trans++;

    printf("  Da gui tien thanh cong.\n");
}

void withdraw(){
	Transaction tr;
	
	printf("  Nhap thong tin cho giao dich \"rut tien\": \n");
	printf("  Nhap ma tai khoan can rut tien: "); read_str(tr.senderId, sizeof(tr.senderId));
	strcpy(tr.receiverId, "");
	printf("  So tien rut: "); tr.amount = read_double();
	strcpy(tr.type, "Withdraw");
	get_current_datetime(tr.date);
	
	int sender_index = -1;
	for(int i = 0; i < no_accounts; i++){
		if(strcmp(accounts[i].accountId, tr.senderId) == 0 ){
			sender_index = i;
			break;
		}
	}
	
	if(sender_index == -1){
		printf("  Tai khoan khong ton tai.\n");
		return;
	}
	
	if(accounts[sender_index].status == 0){
		printf("  Tai khoan dang bi khoa.\n");
		return;
	}
	
	if(tr.amount <= 0){
		printf("  So tien rut phai > 0.\n");
		return;
	}
	
	if(accounts[sender_index].balance < tr.amount){
		printf("  So du khong du.\n");
		return;
	}
	
	accounts[sender_index].balance -= tr.amount;
	
	// lưu lại giao dịch
	get_next_transId(tr.transId);
	transactions[no_trans] = tr;
	no_trans++;
	
	printf("  Da rut thanh cong tu tai khoan.\n");
	
}

void handle_case_7(){

	int choice;

	printf("  1. Chuyen tien.\n");
	printf("  2. Gui tien.\n");
	printf("  3. Rut tien.\n");
	choice = read_choice("  CHON DICH VU (1 - 3): ", "  Lua chon khong phu hop.");
	switch(choice){
		case 1:
			transfer();
			break;
		case 2: 
			deposit();
			break;
		case 3: 
			withdraw();
			break;
		default:
			printf("  Lua chon khong hop le.\n");
	}
}

//=====7============case 7 7=============7====7=========case 7 ==============7==========



//==========8=======case 8=============8============case 8=============case 8==========

int find_transactions_by_accountId(char targetId[], Transaction trans_results[]){
		
	
	int count = 0;
	for(int i = 0; i < no_trans; i++){
		if(strcmp(transactions[i].senderId, targetId) == 0 || strcmp(transactions[i].receiverId, targetId) == 0){
			trans_results[count] = transactions[i];
			count++;
		}
	}
	return count;
}

void print_transactions(Transaction related_transactions[], int num_trans, char accountId[]){// 


	print_line(148, '=');
	printf("| %-20s| %-20s| %-20s| %-20s| %-30s| %-25s|\n", 
	"Ma giao dich", "Ma tai khoan gui", "Ma tai khoan nhan","So tien", "Loai giao dich", "Thoi gian");
	print_line(148,'=');
	
	for(int i = 0; i < num_trans; i++){
		Transaction tr = related_transactions[i];
		char type[30];///
		char in_out[10];///

		if(strcmp(accountId, tr.senderId) == 0) strcpy(in_out, "OUT");///
		else if(strcmp(accountId, tr.receiverId) == 0) strcpy(in_out, "IN");///
		else strcpy(in_out, ""); ///

		sprintf(type, "%s (%s)", tr.type, in_out);
		
		printf("| %-20s| %-20s| %-20s| %-20.2lf| %-30s| %-25s|\n", tr.transId, tr.senderId, tr.receiverId, tr.amount, type, tr.date);///
		
		if(i == num_trans - 1){
			print_line(148,'=');	
		}else{
			print_line(148,'-');
		}
	}
}

void handle_case_8(){
	char targetId[20];
	printf("Nhap ma tai khoan muon xem: "); read_str(targetId, sizeof(targetId));
	
	int account_exist = 0;
	
	for(int i = 0; i < no_accounts; i++){
		if(strcmp(targetId, accounts[i].accountId) == 0){
			account_exist = 1;
			break;
		}
	}
	
	if(account_exist == 0){
		printf("Tai khoan khong ton tai.\n");
		return;
	}
	
	if(no_trans == 0){
		printf("He thong chua co giao dich.\n");
		return;
	}
	
	Transaction related_transactions[MAX_TRANS]; ///
	int found_trans = find_transactions_by_accountId(targetId, related_transactions);
	if(found_trans == 0){
		printf("Khong co giao dich nao lien quan.\n");
		return;    
	}
	
	print_transactions(related_transactions, found_trans, targetId);

	
}
void show_menu() {
    printf("============== BANK ACCOUNT MANAGEMENT ==============\n");
    print_line(53, '=');//
    printf("| %-50s|\n", "1. Them tai khoan moi.");
    print_line(53, '-');
    printf("| %-50s|\n", "2. Cap nhat thong tin tai khoan.");
    print_line(53, '-');
    printf("| %-50s|\n", "3. Quan ly trang thai (Khoa/Xoa).");
    print_line(53, '-');
    printf("| %-50s|\n", "4. Tra cuu tai khoan.");
    print_line(53, '-');
    printf("| %-50s|\n", "5. Danh sach tai khoan.");
    print_line(53, '-');
    printf("| %-50s|\n", "6. Sap xep tai khoan.");
    print_line(53, '-');
    printf("| %-50s|\n", "7. Giao dich.");
    print_line(53, '-');
    printf("| %-50s|\n", "8. Lich su giao dich.");
    print_line(53, '-');
    printf("| %-50s|\n", "9. Thoat.");
    print_line(53, '=');

}

int main(){
	Account sample_accounts[12] = {
	    {"ACC001", "Vuong Quoc Anh", "0901234567", 15000000.00, 1},
	    {"ACC002", "Tran Thi Lan", "0918765432", 5500000.50, 1},
	    {"ACC003", "Le Hoang Son", "0983456789", 123450000.00, 1},
	    {"ACC004", "Pham Mai Dinh", "0367890123", 98000.00, 0}, 
	    {"ACC005", "Huynh Minh Em", "0771122334", 3250000.00, 1},
	    {"ACC006", "Vo Quoc Manh", "0865432109", 78900000.00, 1},
	    {"ACC007", "Quach Thai Cong", "0977654321", 210000.75, 1},
	    {"ACC008", "Doan Minh Hung", "0399887766", 450000000.00, 1},
	    {"ACC009", "Doan Gia Bao", "0944332211", 67000.00, 1},
	    {"ACC010", "Nguyen Thuy Dung", "0889900112", 10000000.00, 1},
	    {"ACC011", "Le Van Lam", "0934567890", 250000.00, 0}, 
	    {"ACC012", "Luong Bang Quang", "0966778899", 17500000.00, 1}
	};
	for(int i = 0; i < sizeof(sample_accounts) / sizeof(Account); i++){///
		add_account(sample_accounts[i]);
	}
	int choice;
	while(1){
		clear_screen();
		show_menu();
		choice = read_choice("Nhap lua chon cua ban: ", "Lua chon khong hop le.");
		
		switch(choice){
			case 1: 
				handle_case_1();
				break;
			case 2:	
				handle_case_2();
				break;
			case 3:	
				handle_case_3();
				break;
			case 4:
				handle_case_4();
				break;
			case 5:
				handle_case_5();
				break;	
			case 6:
				handle_case_6();
				break;
			case 7: 
				handle_case_7();
				break;
			case 8: 
				handle_case_8();
				break;
			case 9:
				printf("Thoat chuong trinh...\n\n");
				exit(0);
			default: 
				printf("Lua chon khong hop le.\n");		
		}
		printf("\n");
		press_key_to_continue();
	} 
	return 0;	
}