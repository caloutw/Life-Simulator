/*===============================*/
/*        	銀行模擬             */
/*         	Ver.2.9    	         */
/*架構建設:1111405053、1111405054*/
/*   程式碼協做:NPTU_Haroiii 	 */
/*===============================*/


//此行建議留下，有問題可以直接與我通訊 
//技術支援 : 國立屏東大學 資訊一甲 Haroiii 
//Discord : NC_OmizuShiro#7187


/*
更新 1.0 :
	1.新增基礎功能
*/  


/*
更新 1.2 :
	1.修復Bug
	2.增加標題
	3.導入銀行資料
	4.增加超商 
*/  


/*
更新 1.5 :
	1.移除工作受傷 
	2.增加賭博:猜數字
	3.增加精力提升LV3
	4.增加電影院
*/  


/*
更新 1.7 :
	1.修復Bug
	2.增加跳過賺錢警告 
	3.新增儲存系統 
*/  


/*
更新 2.0 :
	1.修復Bug
	2.導入登入系統
	3.優化儲存系統
	4.優化系統
	5.增加提醒 
*/


/*
更新 2.1 :
	1.修復Bug
	2.回復工作受傷
*/ 


/*
更新 2.3 :
	1.修復Bug
	2.增加加解密功能，阻止檔案修改 
*/ 


/*
更新 2.4 :
	1.系統優化 
	2.修復Bug 
*/ 


/*
更新 2.8 :
	1.系統優化 
	2.增加加班
	3.降低提早下班機率
	4.修復吃角子老虎機三獎Bug(x100 >> x10)
*/ 

/*
更新 2.9 :
	1.修復帳號刪除問題 
*/ 


//總系統花費時間 : 15h 0m 


#include <iostream>
#include <fstream>
#include <string.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <cstring>

#include "Game.h"

using namespace std;

int menu();

//set boollen
#define bool int
#define true 1
#define false 0


//Game Custom Clear Log Function
int bank_clear(){
	
	//Clear Screen
	system("cls");
	
	//Title
	cout<<"██████████████████ 中央銀行作業系統 ██████████████████\n";
	cout<<"\n";
}




int create_account(){
	string account_array[1000] = {};
	string account_cache[4] = {"","","",""};
	//Read File 
	ifstream readFile ( "Account.HrTx" , ifstream::in ); 
		
	//Load File
	string Fileinput;
	while (readFile >> Fileinput) {};
		
	//Decode
	Fileinput = Decode(Decode(Fileinput));
	
    char split_str[100000];
    strcpy(split_str, Fileinput.c_str());
    char *token = strtok(split_str, "`");
    while (token != NULL)
    {
        account_array[lengthFinder(account_array)] = token;
        token = strtok(NULL, "`");
    }
	
	bank_clear();
	cout<<"請輸入您的名稱(取消登入請輸入0) :";
	cin>>Account.username;
	if(Account.username == "0"){
		menu();
		return 0;
	}
	if(Account.username.length() > 10){
		bank_clear();
		cout<<"名稱最長限制10字元，請重新輸入!";
		sleep(2);
		create_account();
		return 0;
	}
	bank_clear();
	cout<<"請輸入您的帳號 :";
	cin>>Account.accountname;
	bank_clear();
	cout<<"請輸入您的密碼 :";
	cin>>Account.password;
	bank_clear();
	Account.money = "0";
	if(Account.accountname == "GodMode")Account.money = "100000000";
	
	int i=0;
	for(i=0;i<lengthFinder(account_array);i++){
	    strcpy(split_str, account_array[i].c_str());
	    char *token = strtok(split_str, "?");
	    
	    int counter = 0;
	    while (token != NULL)
	    {
	        account_cache[counter] = token;
	        token = strtok(NULL, "?");
	        counter++;
	    }
	    if(Account.accountname == account_cache[1]){
	    	cout<<"創建失敗，已存在相同帳號!";
	    	sleep(2);
	    	menu();
	    	return 0;
		}
	}
	
	if(Fileinput == ""){
		Fileinput += "???`";
	}
	
	Fileinput += Account.username + "?" + Account.accountname + "?" + Account.password + "?" + Account.money + "`";
	
	ofstream createUserFile;
	
	createUserFile.open("Account.HrTx");
	createUserFile << Encode(Encode(Fileinput));
	createUserFile.close();
	
	cout<<"創建完成!";
	sleep(2);
	
	menu();
	return 0;
}

int login_account(){
	string account_array[1000] = {};
	string account_cache[4] = {"","","",""};
	//Read File 
	ifstream readFile ( "Account.HrTx" , ifstream::in ); 
		
	//Load File
	string Fileinput;
	while (readFile >> Fileinput) {};
		
	//Decode
	Fileinput = Decode(Decode(Fileinput));
	
    char split_str[100000];
    strcpy(split_str, Fileinput.c_str());
    char *token = strtok(split_str, "`");
    while (token != NULL)
    {
        account_array[lengthFinder(account_array)] = token;
        token = strtok(NULL, "`");
    }
    
    if(Fileinput == ""){
    	bank_clear();
		cout<<"查無任何帳號!";
		sleep(2); 
    	menu();
		return 0;
	}
    
	bank_clear();
	cout<<"請輸入您的帳號(取消登入請輸入0) :";
	cin>>Account.accountname;
	if(Account.accountname == "0"){
		menu();
		return 0;
	}
	bank_clear();
	cout<<"請輸入您的密碼 :";
	cin>>Account.password;
	bank_clear();
	cout<<"登入中...";
	
	bool login_OK = false;
	int i=0;
	for(i=0;i<lengthFinder(account_array);i++){
	    strcpy(split_str, account_array[i].c_str());
	    char *token = strtok(split_str, "?");
	    
	    int counter = 0;
	    while (token != NULL)
	    {
	        account_cache[counter] = token;
	        token = strtok(NULL, "?");
	        counter++;
	    }
	    if(Account.accountname == account_cache[1]&&Account.password==account_cache[2]){
	    	login_OK = true;
	    	Account.username = account_cache[0];
	    	Account.money = account_cache[3];
		}
	}
	if(login_OK == true){
		bank_clear();
		cout<<Account.username<<" 您好!歡迎光臨!";
		cout<<"\n";
		cout<<"您的餘額還有 : "<< Account.money <<"$ ";
		cout<<"\n";
		cout<<"\n";
		system("pause");
		menu();
		return 0;
	}
	else{
		bank_clear();
		cout<<"登入失敗，請重新確認帳號密碼!";
		sleep(2);
		menu();
		return 0;
	}
}

int Delete_Account(){
	string account_array[1000] = {};
	string account_cache[4] = {"","","",""};
	//Read File 
	ifstream readFile ( "Account.HrTx" , ifstream::in ); 
		
	//Load File
	string Fileinput;
	while (readFile >> Fileinput) {};
		
	//Decode
	Fileinput = Decode(Decode(Fileinput));
	
    char split_str[100000];
    strcpy(split_str, Fileinput.c_str());
    char *token = strtok(split_str, "`");
    while (token != NULL)
    {
        account_array[lengthFinder(account_array)] = token;
        token = strtok(NULL, "`");
    }
    
    if(Fileinput == ""){
    	bank_clear();
		cout<<"查無任何帳號!";
		sleep(2); 
    	menu();
		return 0;
	}
    
	bank_clear();
	cout<<"請輸入您的帳號(取消登入請輸入0) :";
	cin>>Account.accountname;
	if(Account.accountname == "0"){
		menu();
		return 0;
	}
	bank_clear();
	cout<<"請輸入您的密碼 : ";
	cin>>Account.password;
	bank_clear();
	cout<<"登入中...";
	
	bool login_OK = false;
	int i=0;
	for(i=0;i<lengthFinder(account_array);i++){
	    strcpy(split_str, account_array[i].c_str());
	    char *token = strtok(split_str, "?");
	    
	    int counter = 0;
	    while (token != NULL)
	    {
	        account_cache[counter] = token;
	        token = strtok(NULL, "?");
	        counter++;
	    }
	    if(Account.accountname == account_cache[1]&&Account.password==account_cache[2]){
	    	login_OK = true;
	    	Account.username = account_cache[0];
	    	Account.money = account_cache[3];
		}
	}
	if(login_OK == true){
		bank_clear();
		cout<<Account.username<<" 您好!歡迎光臨!";
		cout<<"\n";
		cout<<"您確認您要刪除您的帳號嗎?";
		cout<<"\n";
		cout<<"1. (1)是";
		cout<<"\n";
		cout<<"2. (2)否";
		cout<<"\n";
		cout<<"請輸入 : ";
		int Decide;
		cin>>Decide;
		switch(Decide){
			case 1:{
				bank_clear();
				cout<<Account.username<<" 注意!你將刪除您的帳戶!";
				cout<<"\n";
				cout<<"請再次確認要刪除該帳號嗎?";
				cout<<"\n";
				cout<<"1. (1)是";
				cout<<"\n";
				cout<<"2. (2)否";
				cout<<"\n";
				cout<<"請輸入 : ";
				cin>>Decide;
				switch(Decide){
					case 1:{
						//Set Origin Data
						string Data_Origin =  Account.username + "?" + Account.accountname + "?" + Account.password + "?" + Account.money + "`";
						
						//Find Origin Data Position
						size_t Origin_File_Pos = Fileinput.find(Data_Origin);
						
						//Get Origin Data Before File
						string Origin_File_Before = Fileinput.substr(0,Origin_File_Pos);
						
						//Get Origin Data After File
						string Origin_File_After = Fileinput.substr(Origin_File_Pos + Data_Origin.length(),Fileinput.length());
						
						//Combination User File
						string result_File = Origin_File_Before + Origin_File_After;
						
						ofstream createUserFile;
						
						createUserFile.open("Account.HrTx");
						createUserFile << Encode(Encode(result_File));
						createUserFile.close();
						
						bank_clear();
						cout<<"系統已刪除帳戶!";
						
						Account.username = "";
						Account.money = "";
						Account.accountname ="";
						Account.password="";
						
						sleep(2);
						menu();
						return 0;
						break;
					}
					default:{
						break;
					}
				}
				break;
			}
			default:{
				break;
			}
		}
	}
	else{
		bank_clear();
		cout<<"登入失敗，請重新確認帳號密碼!";
		sleep(2);
		menu();
		return 0;
	}
	menu();
	return 0;
}

int menu(){
	bank_clear();
	
	cout<<"歡迎使用本銀行之系統";
	cout<<"\n";
	cout<<"1. (1) 創建帳戶";
	cout<<"\n";
	cout<<"2. (2) 登入帳戶";
	cout<<"\n";
	cout<<"3. (3) 虛擬世界";
	cout<<"\n";
	cout<<"4. (4) 移除帳戶";
	cout<<"\n";
	cout<<"5. (9) 關閉系統";
	cout<<"\n";
	cout<<"請輸入 : ";
	
	
	int Decide;
	cin>>Decide;
	
	switch(Decide){
		case 1:{
			create_account();
			return 0;
			break;
		}
		case 2:{
			login_account();
			return 0;
			break;
		}
		case 3:{
			system("cls");
			cout<<"進入虛擬世界中...\n";
			sleep(1);
			StartGame();
			break;
		}
		case 4:{
			bank_clear();
			cout<<"刪除帳號該動作非常危險，請慎重考慮!";
			sleep(2); 
			Delete_Account();
			break;
		}
		case 9:{
			exit(1);
			break;
		}
		default:{ 
			menu();
			return 0;
			break;
		}
	}
	menu();
	return 0;
}

int main(){
	//alert
	//Clear Screen
	system("cls");
	cout<<"本作品為虛擬世界\n";
	sleep(1);
	cout<<"如與現實雷同，純屬巧合\n";
	sleep(1);
	cout<<"內有賭博元素，請勿沉迷,十賭九輸，遠離賭博，享受人生!\n";
	sleep(2);
	system("cls");
	cout<<"遊戲警告 : 輸入非選擇之字元會導致程式出錯\n";
	sleep(1);
	cout<<"架構建設:1111405053、1111405054\n";
	cout<<"技術支援 : NPTU_Haroiii";
	//此行建議留下，有問題可以直接與我通訊 
	//技術支援 : 國立屏東大學 資訊一甲 Haroiii 
	//Discord : NC_OmizuShiro#7187
	cout<<"\n";
	cout<<"\n";
	//wait user
	system("pause");
	
	//Clear Screen
	system("cls");
	menu();
	return 0;
}
