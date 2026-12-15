/*===============================*/
/*        	  模擬人生     	 	 */
/*            Ver.2.4         	 */
/*架構建設:1111405053、1111405054*/
/*   程式碼協做:NPTU_Haroiii 	 */
/*===============================*/

//include File
#include <stdio.h>
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>

//set boollen
#define bool int
#define true 1
#define false 0

//use C++ language
using namespace std;


//login information array
struct account{
	string username;
	string accountname;
	string password;
	string money;
}Account;

bool isGuest = true; 




//Ready All Main Function
int HomeMenu();
int Casino();
int Work();
int SuperMarket();
int LoginAccount();
int login_Mode();


//Set User Money
int User_Money = 0;
//Set User Where
string User_Point = "家";
//Set User State
string User_State = "None";
//Set User State Time
int User_State_Time = 0;
//Set User State Max Time,origin is 3 times
int User_State_Max_Time = 3;

//User is Skip System No Money Alert
bool Skip_Alert_No_Money = false;

//Work Max Time,origin is 25s
int Max_Work_Time = 25;
//Work Min Time,origin is 1s
int Min_Work_Time = 1;




//Base64 Encode And Decode
string Encode(string data) {
    char sEncodingTable[] = {
      'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H',
      'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
      'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X',
      'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
      'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n',
      'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
      'w', 'x', 'y', 'z', '0', '1', '2', '3',
      '4', '5', '6', '7', '8', '9', '+', '/'
    };

    size_t in_len = data.size();
    size_t out_len = 4 * ((in_len + 2) / 3);
    std::string ret(out_len, '\0');
    size_t i;
    char *p = const_cast<char*>(ret.c_str());

    for (i = 0; i < in_len - 2; i += 3) {
      *p++ = sEncodingTable[(data[i] >> 2) & 0x3F];
      *p++ = sEncodingTable[((data[i] & 0x3) << 4) | ((int) (data[i + 1] & 0xF0) >> 4)];
      *p++ = sEncodingTable[((data[i + 1] & 0xF) << 2) | ((int) (data[i + 2] & 0xC0) >> 6)];
      *p++ = sEncodingTable[data[i + 2] & 0x3F];
    }
    if (i < in_len) {
      *p++ = sEncodingTable[(data[i] >> 2) & 0x3F];
      if (i == (in_len - 1)) {
        *p++ = sEncodingTable[((data[i] & 0x3) << 4)];
        *p++ = '=';
      }
      else {
        *p++ = sEncodingTable[((data[i] & 0x3) << 4) | ((int) (data[i + 1] & 0xF0) >> 4)];
        *p++ = sEncodingTable[((data[i + 1] & 0xF) << 2)];
      }
      *p++ = '=';
    }

    return ret;
  }


static char CharToSixBit(char c) {
	char lookupTable[] = {
		'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
		'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
		'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n',
		'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
		'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'
	};

	if (c == '=')
	{
		return 0;
	}
	else
	{
		for (int x = 0; x < 64; x++)
		{
			if (lookupTable[x] == c)
				return (char)x;
		}

		return 0;
	}
}

static string Decode(string data) {
	int length, length2, length3;
	int blockCount;
	int paddingCount = 0;
	int dataLength = data.length();

	length = dataLength;
	blockCount = length / 4;
	length2 = blockCount * 3;

	for (int x = 0; x < 2; x++)
	{
		if (data[length - x - 1] == '=')
			paddingCount++;
	}

	char* buffer = new char[length];
	char* buffer2 = new char[length2];

	for (int x = 0; x < length; x++)
	{
		buffer[x] = CharToSixBit(data[x]);
	}

	char b, b1, b2, b3;
	char temp1, temp2, temp3, temp4;

	for (int x = 0; x < blockCount; x++)
	{
		temp1 = buffer[x * 4];
		temp2 = buffer[x * 4 + 1];
		temp3 = buffer[x * 4 + 2];
		temp4 = buffer[x * 4 + 3];

		b = (char)(temp1 << 2);
		b1 = (char)((temp2 & 48) >> 4);
		b1 += b;

		b = (char)((temp2 & 15) << 4);
		b2 = (char)((temp3 & 60) >> 2);
		b2 += b;

		b = (char)((temp3 & 3) << 6);
		b3 = temp4;
		b3 += b;

		buffer2[x * 3] = b1;
		buffer2[x * 3 + 1] = b2;
		buffer2[x * 3 + 2] = b3;
	}

	length3 = length2 - paddingCount;
	string result;

	for (int x = 0; x < length3; x++)
	{
		result += buffer2[x];
	}

	delete[] buffer;
	delete[] buffer2;

	return result;
}




//Length Finder Like Javascript array.length, But is return 
int lengthFinder(string Finder[1000]){
	int counter = 0;
	while(Finder[counter]!=""){counter++;};
	return counter;
}

//Save Function 
int AutoSave(){
	//if No Guest,Go Save File
	if(isGuest == false){
		//Set Account Array to loaclhost
		string account_array[1000] = {};
		string account_cache[4] = {"","","",""};
		
		//Read File 
		ifstream readFile ( "Account.HrTx" , ifstream::in ); 
		
		//Load File
		string Fileinput;
		while (readFile >> Fileinput) {};
		
		//Decode
		Fileinput = Decode(Decode(Fileinput));
		
		//Split Account
	    char split_str[100000];
	    strcpy(split_str, Fileinput.c_str());
	    char *token = strtok(split_str, "`");
	    while (token != NULL)
	    {
	        account_array[lengthFinder(account_array)] = token;
	        token = strtok(NULL, "`");
	    }
	    ostringstream Money_String;
    	Money_String << User_Money;
    	
    	//Create New Data
    	string Data_New = Account.username + "?" + Account.accountname + "?" + Account.password + "?" + Money_String.str() + "`";
    	
    	//Set Origin Data
		string Data_Origin =  Account.username + "?" + Account.accountname + "?" + Account.password + "?" + Account.money + "`";
		
		//Find Origin Data Position
		size_t Origin_File_Pos = Fileinput.find(Data_Origin);
		
		//Get Origin Data Before File
		string Origin_File_Before = Fileinput.substr(0,Origin_File_Pos);
		
		//Get Origin Data After File
		string Origin_File_After = Fileinput.substr(Origin_File_Pos+Data_Origin.length(),Fileinput.length() - 1);
		
		//Combination User File
		string result_File = Origin_File_Before + Data_New + Origin_File_After;
		
		ofstream createUserFile;
		
		//Encode
		createUserFile.open("Account.HrTx");
		createUserFile << Encode(Encode(result_File));
		createUserFile.close();
		
		Account.money = Money_String.str();
	}
	return User_Money;
} 



//Game Custom Clear Log Function
int log_clear(){
	
	//Clear Screen
	system("cls");
	
	//Title
	if(isGuest == true)
		cout<<"█████ Guest █ 錢包: "<<User_Money<<"$ █ 位置: "<<User_Point<<" █"<<" 精神加成: "<<User_State_Time<<" █████\n";
	else if(isGuest == false){
		cout<<"█████ "<<Account.username<<" █ 錢包: "<<User_Money<<"$ █ 位置: "<<User_Point<<" █"<<" 精神加成: "<<User_State_Time<<" █████\n";
	}
	cout<<"\n";
}

//Work
int Work(){
	//User At 工廠 
	User_Point = "工廠";
	
	//Clear Screen
	log_clear();
	
	//rand() Reset
	srand(time(NULL));
	
	//Set Work Time
	int Time = (rand() % Max_Work_Time) + Min_Work_Time;
	//Set Money(1 $/s)
	int Money = Time;
	
	//Total Get Money
	int Total_Money = Money;
	
	if(User_State == "Spiritual_Lift_LV1"){
		//User State Time Used
		User_State_Time -= 1;
		//If User State Time is Max
		if(User_State_Time == 0){
			//Reset it  
			User_State = "None";
		}
		Money *= 2;
		cout<<"你精神良好!薪資x2";
		sleep(1);
	}
	else if(User_State == "Spiritual_Lift_LV2"){
		//User State Time Used
		User_State_Time -= 1;
		//If User State Time is Max
		if(User_State_Time == 0){
			//Reset it  
			User_State = "None";
		}
		Money *= 3;
		cout<<"你精神振奮!薪資x3";
		sleep(1);
	}
	else if(User_State == "Spiritual_Lift_LV3"){
		//User State Time Used
		User_State_Time -= 1;
		//If User State Time is Max
		if(User_State_Time == 0){
			//Reset it  
			User_State = "None";
		}
		Money *= 5;
		cout<<"你過動!薪資x5";
		sleep(1);
	}
	
	//Set For Loop,Tell User Last Time
	int i;
	int Boss_Feeling;
	for(i=Time;i>0;i--){
		//Rand() reset
		srand(time(NULL) - i*i);
		
		Boss_Feeling = rand()%50+1;
		
		//Clear Screen
		log_clear();
		//Show Last Time
		cout<<"距離下班還有 "<<i<<" 秒";
		//Wait Time
		sleep(1);
		
		//Boss is Happy today
		if(Boss_Feeling >= 48){
			//Yes!
			//He Short Your Work time!
			i = 1;
			//Clear Screen
			log_clear();
			
			//Congratulations!
			cout<<"老闆今天很高興，因為你提早完成工作了!";
			cout<<"\n";
			cout<<"他決定放你下班!";
			
			//Wait 2 sec
			sleep(2);
		}
		
		
		//You Hurt
		if(Boss_Feeling == 1){
			//You Hurt Youself
			//You Addition Your Work time!
			i += 8;
			//Clear Screen
			log_clear();
			
			//Congratulations!
			cout<<"你在工作中受傷了!";
			cout<<"\n";
			cout<<"不得已延長了10秒鐘";
			
			//Wait 2 sec
			sleep(2);
		}
	}

	//Work Complate! Add Money to Use Account
	User_Money += Money;
	
	//Save
	AutoSave();
	
	//Ask User Want Add Work Time
	int Decide;
	
	//User At 工廠休息室 
	User_Point = "工廠休息室";
	
	//Clear Screen
	log_clear();
	cout<<"請問您是否要加班?";
	cout<<"\n";
	cout<<"1. (1) 是 (薪資x2)";
	cout<<"\n";
	cout<<"2. (2) 否";
	cout<<"\n";
	cout<<"請輸入 : ";
	
	//user input Decide
	cin>>Decide;
	
	switch(Decide){
		case 1:{
			//User At 工廠 
			User_Point = "工廠";
			
			for(i=Time;i>0;i--){
				//Rand() reset
				srand(time(NULL) - i*i);
				
				Boss_Feeling = rand()%50+1;
				
				//Clear Screen
				log_clear();
				//Show Last Time
				cout<<"加班下班還有 "<<i<<" 秒";
				//Wait Time
				sleep(1);
				
				//Boss is Happy today
				if(Boss_Feeling >= 48){
					//Yes!
					//He Short Your Work time!
					i = 1;
					//Clear Screen
					log_clear();
					
					//Congratulations!
					cout<<"老闆今天很高興，因為你提早完成工作了!";
					cout<<"\n";
					cout<<"他決定放你下班!";
					
					//Wait 2 sec
					sleep(2);
				}
				
				
				//You Hurt
				if(Boss_Feeling == 1){
					//You Hurt Youself
					//You Addition Your Work time!
					i += 8;
					//Clear Screen
					log_clear();
					
					//Congratulations!
					cout<<"你在工作中受傷了!";
					cout<<"\n";
					cout<<"不得已延長了10秒鐘";
					
					//Wait 2 sec
					sleep(2);
				}
			}
			//Work Complate! Add Money to Use Account
			Money *= 2;
			User_Money += Money;
			
			//Save
			AutoSave();
			
			Total_Money += Money;
			break;
		}
		default:{
			break;
		}
	}
	
	//User At 馬路 
	User_Point = "馬路";
	
	//Clear Screen
	log_clear();
	
	//Show Result
	cout<<"你已賺取"<<Total_Money<<"$ !";
	
	//wait 2 sec
	sleep(2);
	
	//Exit Screen Save
	AutoSave();
	
	//Go Back StartGame
	HomeMenu();
	return 0;
}

//Slot Machine
int Slot_Machine(){
	//Clear Screen
	log_clear();
	
	//Welcome 
	cout<<"您好，歡迎來到吃角子老虎機";
	cout<<"\n";
	
	int Bet_Money = 0;
	//Ask How Much Bet
	cout<<"請下注金額 (最大可下注 "<<User_Money<<"$ ) : ";
	cin>>Bet_Money;
	
	
	//Judge is Input Bigger User Money
	if(Bet_Money>User_Money||Bet_Money<=0){
		
		//User At 馬路,Please Don't Bet Bigger then User Money
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		cout<<"你來鬧的嗎?滾!";
		sleep(2);
		HomeMenu();
		return 0;
	}
	
	//Subduct User Money
	User_Money -= Bet_Money;
	//Clear Screen
	log_clear();
	
	//Save
	AutoSave();
	
	//Show Slot Machine Style
	cout<<"===========\n";
	cout<<"=  * * *  =\n";
	cout<<"=  7 7 7  =\n";
	cout<<"=  * * *  =\n";
	cout<<"===========\n";
	
	//Wait it 1 Sec Ready Start Game
	sleep(1);
	
	//set Three Number
	int Num[3]={7,7,7},i,j;
	
	//Slot Machine Have Three Number,Set Three
	for(i=0;i<3;i++){
		//rand() Reset
		srand(time(NULL));
	
		//Roll Time,Max Roll 20 Times
		int Time = (rand() % 20) + 1;
		
		//Roll it
		for(j=0;j<Time;j++){
			
			//Roll Number Add 1
			Num[i] += 1;
			
			//if Bigger Reset it
			if(Num[i] == 10)
				Num[i] = 0;
			
			//Clear Screen
			log_clear();
			
			//Show Slot Machine Style
			cout<<"===========\n";
			cout<<"=  * * *  =\n";
			cout<<"=  "<<Num[0]<<" "<<Num[1]<<" "<<Num[2]<<"  =\n";
			cout<<"=  * * *  =\n";
			cout<<"===========\n";
			
			//Wait it 1 Sec Ready Next Number
			nanosleep((const struct timespec[]){{0, 250000000L}}, NULL);
		}
	}
	
	//User Can See result
	Sleep(1); 
	
	//Count for How Many 7
	int How_Many_Senven = 0;
	
	//Count it
	for(i=0;i<3;i++){
		if(Num[i] == 7)
			How_Many_Senven += 1;
	}
	
	//Settlemen
	switch(How_Many_Senven){
		case(3):{
			//Add User Money
			User_Money += Bet_Money * 1000;
			
			//Clear Screen
			log_clear();
			
			//Congratulations!
			cout<<"中大獎拉，你吃了啥我也要!";
			cout<<"\n";
			cout<<"您賺到了 : "<< Bet_Money*1000 <<"!";
			cout<<"\n";
			break;
		}
		case(2):{
			//Add User Money
			User_Money += Bet_Money * 100;
			
			//Clear Screen
			log_clear();
			
			//Congratulations!
			cout<<"中二獎拉，差一點點!";
			cout<<"\n";
			cout<<"您賺到了 : "<< Bet_Money*100 <<"!";
			cout<<"\n";
			break;
		}
		case(1):{
			//Add User Money
			User_Money += Bet_Money * 10;
			
			//Clear Screen
			log_clear();
			
			//Congratulations!
			cout<<"中三獎拉，真不錯!";
			cout<<"\n";
			cout<<"您賺到了 : "<< Bet_Money*10 <<"!";
			cout<<"\n";
			break;
		}
		default:{
			//Clear Screen
			log_clear();
			
			//Congratulations!
			cout<<"沒有中獎，下次再試試!";
			cout<<"\n";
			break;
		}
	}
	//wait User Read Message
	sleep(2);
	
	//Check User Input,include to choice
	string Decide = ""; 
	
	//Set choice
	bool Choice = false;
	
	//Clear Screen
	log_clear();
	
	//Judge User is Poor
	if(User_Money <= 0){
		//User At 馬路 
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		//alert User
		cout<<"您沒有錢!請勿逗留於此!";
		cout<<"\n";
		
		//wait 2 sec
		sleep(2);
		 
		//Go Back to Home
		HomeMenu();
		return 0;
		
	}
	
	//Save
	AutoSave();
	
	//Ask User Want Countiued
	cout<<"還要繼續留在 吃角子老虎機 嗎?";
	cout<<"\n";
	cout<<"請輸入 Yes | No : ";
	cin>>Decide;
	
	(Decide == "Yes")?Choice = true:Choice = false;
	if(Choice == true){
		Slot_Machine();
		return 0;
	}
	else{
		Casino();
		return 0;
	}
}


//Bet Min and Max
int Bet_Max_Min(){
	//Clear Screen
	log_clear();
	
	//Welcome 
	cout<<"您好，歡迎來到比大小";
	cout<<"\n";
	
	int Bet_Money = 0;
	//Ask How Much Bet
	cout<<"請下注金額 (最大可下注 "<<User_Money<<"$ ) : ";
	cin>>Bet_Money;
	
	
	//Judge is Input Bigger User Money
	if(Bet_Money>User_Money||Bet_Money<=0){
		
		//User At 馬路,Please Don't Bet Bigger then User Money
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		cout<<"你來鬧的嗎?滾!";
		sleep(2);
		HomeMenu();
		return 0;
	}
	
	//Subduct User Money
	User_Money -= Bet_Money;
	//Clear Screen
	log_clear();
	
	//Save
	AutoSave();
	
	//User Number,And Big or Small
	int User_Number = 0,Bigger = 0;
	
	//User Enter Number
	//Why Only 2~9? Because User Bet 1 or 10,Just Only Select Big or Small,User always Win or Draw
	cout<<"請輸入數字(2 到 9) : ";
	cin>>User_Number;
	
	
	//Judge User input 
	if(User_Number>9||User_Number<2){
		
		//User At 馬路,Please Don't Input Casually Number
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		cout<<"你來鬧的嗎?滾!";
		sleep(2);
		HomeMenu();
		return 0;
	}
	
	//Clear Screen
	log_clear();
	
	//User Enter Bigger or Small
	cout<<"比大比小:";
	cout<<"\n";
	cout<<"1. (1) 大";
	cout<<"\n";
	cout<<"2. (2) 小";
	cout<<"\n";
	cout<<"請輸入 : ";
	cin>>Bigger;
	
	//Judge User input Big or Small
	if(Bigger>2||Bigger<1){
		
		//User At 馬路,Please Don't input casually Number
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		cout<<"你來鬧的嗎?滾!";
		sleep(2);
		HomeMenu();
		return 0;
	}
		
	
	//Com Select
	int Com_Number = 0;
	
	//Set For Loop,Then User Know Process
	int i=0;
	for(i=0;i<10;i++){
		//Clear Screen
		log_clear();
		
		//rand() Reset
		srand(time(NULL)+i);
	
		//Rand Computer Number
		Com_Number = (rand() % 10) + 1;
		
		//Show it
		cout<<User_Number<<" VS "<<Com_Number;
		
		nanosleep((const struct timespec[]){{0, 250000000L}}, NULL);
	}
	
	//User Can See result
	Sleep(1); 
	
	if(Bigger == 1&&User_Number>Com_Number){
		//Add User Money
		User_Money += Bet_Money * 2;
			
		//Clear Screen
		log_clear();
			
		//Congratulations!
		cout<<"恭喜!你贏了!";
		cout<<"\n";
		cout<<"您賺到了 : "<< Bet_Money*2 <<"!";
		cout<<"\n";
	}
	else if(Bigger == 2&&User_Number<Com_Number){
		//Add User Money
		User_Money += Bet_Money * 2;
			
		//Clear Screen
		log_clear();
			
		//Congratulations!
		cout<<"恭喜!你贏了!";
		cout<<"\n";
		cout<<"您賺到了 : "<< Bet_Money*2 <<"!";
		cout<<"\n";
	}
	else if(User_Number==Com_Number){
		//Add User Money
		User_Money += Bet_Money;
			
		//Clear Screen
		log_clear();
			
		//Congratulations!
		cout<<"平手!";
		cout<<"\n";
		cout<<"您賺到了 : "<< Bet_Money <<"!";
		cout<<"\n";
	}
	else{
		//Clear Screen
		log_clear();
			
		//Congratulations!
		cout<<"您輸了!請再接再厲!";
		cout<<"\n";
	}
	
	//wait User Read Message
	sleep(2);
	
	//Check User Input,include to choice
	string Decide = ""; 
	
	//Set choice
	bool Choice = false;
	
	//Clear Screen
	log_clear();
	
	//Judge User is Poor
	if(User_Money <= 0){
		//User At 馬路 
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		//alert User
		cout<<"您沒有錢!請勿逗留於此!";
		cout<<"\n";
		
		//wait 2 sec
		sleep(2);
		 
		//Go Back to Home
		HomeMenu();
		return 0;
		
	}
	
	//Save
	AutoSave();
	
	//Ask User Want Countiued
	cout<<"還要繼續留在 比大小 嗎?";
	cout<<"\n";
	cout<<"請輸入 Yes | No : ";
	cin>>Decide;
	
	(Decide == "Yes")?Choice = true:Choice = false;
	if(Choice == true){
		Bet_Max_Min();
		return 0;
	}
	else{
		Casino();
		return 0;
	}
		
}

//Guess Number
int Guess_Number(){
	//Clear Screen
	log_clear();
	
	//Welcome 
	cout<<"您好，歡迎來到猜數字";
	cout<<"\n";
	
	int Bet_Money = 0;
	//Ask How Much Bet
	cout<<"請下注金額 (最大可下注 "<<User_Money<<"$ ) : ";
	cin>>Bet_Money;
	
	
	//Judge is Input Bigger User Money
	if(Bet_Money>User_Money||Bet_Money<=0){
		
		//User At 馬路,Please Don't Bet Bigger then User Money
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		cout<<"你來鬧的嗎?滾!";
		sleep(2);
		HomeMenu();
	}
	
	//Subduct User Money
	User_Money -= Bet_Money;
	//Clear Screen
	log_clear();
	
	//Save
	AutoSave();
	
	//User Number,And Big or Small
	int User_Number = 0,Bigger = 0;
	
	//User Enter Number
	cout<<"請輸入數字(1 到 20) : ";
	cin>>User_Number;
	
	
	//Judge User input 
	if(User_Number>20||User_Number<1){
		
		//User At 馬路,Please Don't Input Casually Number
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		cout<<"你來鬧的嗎?滾!";
		sleep(2);
		HomeMenu();
		return 0;
	}
	
	//Clear Screen
	log_clear();
	
	//rand() Reset
	srand(time(NULL));
	
	//get Roll Animation
	int Roll_Time = rand() % 50 + 1;
	
	//Get Roll result
	int Roll_Number;
	
	//for loop ,show animation
	int i = 0;
	for(i = 0;i<Roll_Time;i++){
		//Clear Screen
		log_clear();
		
		//Rand it
		srand(time(NULL)+i);
		Roll_Number = rand() % 20 + 1;
		
		//Show Number
		cout<<"Lucky Number is : "<<Roll_Number<<"...";
		nanosleep((const struct timespec[]){{0, 150000000L}}, NULL);
	}
	//Clear Screen
	log_clear();
	
	//Show Final Number
	cout<<"Lucky Number is : "<<Roll_Number<<"!";
	
	//wait 1 sec
	sleep(1);
	
	if(User_Number != Roll_Number){
		//Clear Screen
		log_clear();
			
		//Congratulations!
		cout<<"您輸了!請再接再厲!";
		cout<<"\n";
	}
	else{
		//Add User Money
		User_Money += Bet_Money * 2;
			
		//Clear Screen
		log_clear();
			
		//Congratulations!
		cout<<"恭喜!你贏了!";
		cout<<"\n";
		cout<<"您賺到了 : "<< Bet_Money * 20 <<"!";
		cout<<"\n";
	}
	
	//wait User Read Message
	sleep(2);
	
	//Check User Input,include to choice
	string Decide = ""; 
	
	//Set choice
	bool Choice = false;
	
	//Clear Screen
	log_clear();
	
	//Judge User is Poor
	if(User_Money <= 0){
		//User At 馬路 
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		//alert User
		cout<<"您沒有錢!請勿逗留於此!";
		cout<<"\n";
		
		//wait 2 sec
		sleep(2);
		 
		//Go Back to Home
		HomeMenu();
		return 0;
		
	}
	
	//Save
	AutoSave();
	
	//Ask User Want Countiued
	cout<<"還要繼續留在 猜數字 嗎?";
	cout<<"\n";
	cout<<"請輸入 Yes | No : ";
	cin>>Decide;
	
	(Decide == "Yes")?Choice = true:Choice = false;
	if(Choice == true){
		Guess_Number();
		return 0;
	}
	else{
		Casino();
		return 0;
	}
} 



//Casino
int Casino(){
	//Judge User is Poor
	if(User_Money <= 0){
		//User At 馬路 
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		//alert User
		cout<<"您沒有錢!請勿逗留於此!";
		cout<<"\n";
		
		//wait 2 sec
		sleep(2);
		 
		//Go Back to Home
		HomeMenu();
		return 0;
		
	}
	
	//User At 賭場 
	User_Point = "賭場";
	
	//Clear Screen
	log_clear();
	
	//Check User Input,include to choice
	int Decide; 
	
	//Set choice
	bool Choice = false;
	
	//Ask User Want Play What
	cout<<"您好，請選擇您要賭博的遊戲:";
	cout<<"\n";
	cout<<"1. (1) 吃角子老虎機 (最大倍率 x1000)";
	cout<<"\n";
	cout<<"2. (2) 比大小 (最大倍率 x2)";
	cout<<"\n";
	cout<<"3. (3) 猜數字 (最大倍率 x20)";
	cout<<"\n";
	cout<<"4. (9) 離開";
	cout<<"\n";
	cout<<"請輸入 : ";
	
	//input Decide
	cin >> Decide;
	
	//Judge User want go
	switch(Decide){
		case 1:{
			Slot_Machine();
			return 0;
			break;
		}
		case 2:{
			Bet_Max_Min();
			return 0;
			break;
		}
		case 3:{
			Guess_Number();
			return 0;
			break;
		}
		case 9:{
			HomeMenu();
			return 0;
			break;
		}
		default:{
			Casino();
			return 0;
			break;
		}
	}
}

//Donate
int Donate(){
	//Judge User is Poor
	if(User_Money <= 0){
		//User At 馬路 
		User_Point = "馬路";
		
		//Clear Screen
		log_clear();
		
		//alert User
		cout<<"您沒有錢!請勿逗留於此!";
		cout<<"\n";
		
		//wait 2 sec
		sleep(2);
		 
		//Go Back to Home
		HomeMenu();
		return 0;
	}
	
	//Clear Screen
	log_clear();
	
	//Set Donate_Money
	int Donate_Money = 0;
	//Ask How Much Bet
	cout<<"要捐多少呢? (最大可捐 "<<User_Money<<"$ ,0 可取消) : ";
	cin>>Donate_Money;
	
	
	//Judge is Input Bigger User Money
	if(Donate_Money>User_Money||Donate_Money<0){
		//Clear Screen
		log_clear();
		
		//No Money
		cout<<"您的現金不足!";
		sleep(2);
		Donate();
		return 0;
	}
	
	if(Donate_Money==0){
		//Clear Screen
		log_clear();
		
		//No Money
		cout<<"好的";
		sleep(2);
		SuperMarket();
		return 0;
	}
	
	//Subduct User Money
	User_Money -= Donate_Money;
	
	//Save
	AutoSave();
	
	//Clear Screen
	log_clear();
		
	//No Money
	cout<<"感謝您的幫助!";
	sleep(2);
	
	SuperMarket();
	return 0;
}

//SuperMarket
int SuperMarket(){
	
	//User At 超商 
	User_Point = "超商";
	
	//Clear Screen
	log_clear();
	
	//Check User Input,include to choice
	int Decide; 
	
	cout<<"歡迎光臨，要買什麼?";
	cout<<"\n";
	cout<<"1. (1) 提神飲料(2次 工作薪水x3) 15$";
	cout<<"\n";
	cout<<"2. (2) 刮刮樂(40%中獎) 25$";
	cout<<"\n";
	cout<<"3. (3) 捐錢錢";
	cout<<"\n";
	cout<<"4. (9) 離開";
	cout<<"\n";
	cout<<"請輸入  : ";
		
	//input Decide
	cin >> Decide;
	
	//Judge User Want
	switch(Decide){
		case 1:{
			//Judge User Have Money
			if(User_Money < 15){
				//Clear Screen
				log_clear();
				
				//No Money
				cout<<"您的現金不足!";
				sleep(2);
				break;
			}
			//User Already Have User_State_Time
			if(User_State_Time != 0&&User_State != "Spiritual_Lift_LV1"){
				//Clear Screen
				log_clear();
				
				//Ask User 
				cout<<"您還有精神加成，剩餘 " << User_State_Time << "次，確定需要再次購買?";
				cout<<"\n";
				cout<<"此動作會重置精神加成次數!";
				cout<<"\n";
				cout<<"1.(1) 購買";
				cout<<"\n";
				cout<<"2.(2) 取消";
				cout<<"\n";
				cout<<"請輸入  : ";
				
				//input Decide
				cin >> Decide;
				if(Decide == 2)break;
			}
			
			//Subduct User Money
			User_Money -= 15;
			
			//Save
			AutoSave();
			
			//Increase Spirit
			if(User_State_Time != 0&&User_State == "Spiritual_Lift_LV1"){
				//Clear Screen
				log_clear();
				cout<<"您已經睡覺過了，因此精力加倍!";
				
				//Give User State
				User_State = "Spiritual_Lift_LV3";
				User_State_Time = 2;
				//wait 2 sec
				sleep(2);
			}
			else{
				//Give User State
				User_State = "Spiritual_Lift_LV2";
				User_State_Time = 2;
			}
			
			//Clear Screen
			log_clear();
				
			//Congratulations!
			cout<<"已購買!";
			cout<<"\n";
			sleep(2);
			break;
		}
		case 2:{
			//Judge User Have Money
			if(User_Money < 25){
				//Clear Screen
				log_clear();
				
				//No Money
				cout<<"您的現金不足!";
				sleep(2);
				break;
			}
			
			//Subduct User Money
			User_Money -= 25;
			
			//Save
			AutoSave();
			
			//Clear Screen
			log_clear();
			
			//rand() Reset
			srand(time(NULL));
			
			//Rand Computer Number
			int Percent_Number = (rand() % 100) + 1;
			
			//40%
			if(Percent_Number <= 40){
				//rand() Reset
				srand(time(NULL));
				
				//is Big Prize Time
				int isPrize = (rand() % 100000) + 1;
				
				//Rand Computer Number
				int Win_Money = (rand() % 50) + 1;
				
				//BigPrize
				if(isPrize >= 99999){
					Win_Money *= 10000;
				}
				
				//Add User Money
				User_Money += Win_Money;
					
				//Clear Screen
				log_clear();
				
				//Congratulations!
				cout<<"恭喜!你中獎了!";
				cout<<"\n";
				cout<<"您賺到了 : "<< Win_Money <<"!";
				cout<<"\n";
			}
			else{
				//Clear Screen
				log_clear();
				
				//Congratulations!
				cout<<"您沒中獎，請下次再來!";
				cout<<"\n";
			}
			sleep(2);
			break;
		}
		case 3:{
			Donate();
			return 0;
			break;
		} 
		case 9:{
			HomeMenu();
			return 0;
			break;
		}
		default:{
			break;
		}
	}
	
	//Exit Screen Save
	AutoSave();
	
	SuperMarket();
	return 0;
}

int Cinema(){
	//User At 電影院 
	User_Point = "電影院";
	
	//Clear Screen
	log_clear();
	
	//Check User Input,include to choice
	int Decide; 
	cout<<"您好，請選擇您要看的電影:";
	cout<<"\n";
	cout<<"1. (1) Rick Roll 999$";
	cout<<"\n";
	cout<<"2. (2) 統神端火鍋 888$";
	cout<<"\n";
	cout<<"3. (3) 薯片 50$";
	cout<<"\n";
	cout<<"4. (4) Let let go 20$";
	cout<<"\n";
	cout<<"5. (9) 離開";
	cout<<"\n";
	cout<<"請輸入  : ";
		
	//input Decide
	cin >> Decide;
		
	//Judge User want what
	switch(Decide){
		case 1:{
			//Judge User Have Money
			if(User_Money < 999){
				//Clear Screen
				log_clear();
				
				//No Money
				cout<<"您的現金不足!";
				break;
			}
			
			//Subduct User Money
			User_Money -= 999;
			
			//Save
			AutoSave();
			
			//Clear Screen
			log_clear();
			cout<<"感謝購買，以下為您的網址，瀏覽器輸入後即可觀看:";
			cout<<"\n";
			cout<<"https://www.youtube.com/watch?v=dQw4w9WgXcQ";
			break;
		}
		case 2:{
			if(User_Money < 888){
				//Clear Screen
				log_clear();
				
				//No Money
				cout<<"您的現金不足!";
				break;
			}
			
			//Subduct User Money
			User_Money -= 888;
			
			//Save
			AutoSave();
			
			//Clear Screen
			log_clear();
			
			cout<<"感謝購買，以下為您的網址，瀏覽器輸入後即可觀看:";
			cout<<"\n";
			cout<<"https://www.youtube.com/watch?v=ULUMgnBIRfk";
			break;
		}
		case 3:{
			if(User_Money < 50){
				//Clear Screen
				log_clear();
				
				//No Money
				cout<<"您的現金不足!";
				break;
			}
			//Subduct User Money
			User_Money -= 50;
			
			//Save
			AutoSave();
			
			//Clear Screen
			log_clear();
			
			cout<<"感謝購買，以下為您的網址，瀏覽器輸入後即可觀看:";
			cout<<"\n";
			cout<<"https://www.youtube.com/watch?v=WIRK_pGdIdA";
			break;
		}
		case 4:{
			if(User_Money < 20){
				//Clear Screen
				log_clear();
				
				//No Money
				cout<<"您的現金不足!";
				break;
			}
			//Subduct User Money
			User_Money -= 20;
			
			//Save
			AutoSave();
			
			//Clear Screen
			log_clear();
			
			cout<<"感謝購買，以下為您的網址，瀏覽器輸入後即可觀看:";
			cout<<"\n";
			cout<<"https://www.youtube.com/watch?v=uapUwZuVnOU";
			break;
		}
		case 9:{
			//Exit Screen Save
			HomeMenu();
			return 0;
			break;
		}
		default:{
			Cinema();
			return 0;
			break;
		}
	}
	cout<<"\n";
	cout<<"\n";
	//wait user
	system("pause");
	
	//Exit Screen Save
	AutoSave();
	
	Cinema();
	return 0;
}



//Start
int HomeMenu(){
	//User At 家 
	User_Point = "家";
	
	//Clear Screen
	log_clear();
	
	//Check User Input,include to choice
	int Decide; 
	
	//Start
	//User No Money
	if(User_Money <= 0&&Skip_Alert_No_Money == false){
		
		//Ask User Want Earn Money
		cout<<"您沒有錢，是否賺錢 (1 $/s):";
		cout<<"\n";
		cout<<"1. (1) 是";
		cout<<"\n";
		cout<<"2. (2) 否";
		cout<<"\n";
		cout<<"請輸入  : ";
		
		//input Decide
		cin >> Decide;
		
		//if Decide = Yes Go to Work,if Decide = No Return Judge Again
		switch(Decide){
			case 1:{
				Work();
				return 0;
				break;
			}
			case 2:{
				Skip_Alert_No_Money = true;
				HomeMenu();
				return 0;
				break;
			}
			default:{
				return 0;
				break;
			}
		}
	}
	//User Have Money
	else if(User_Money > 0||Skip_Alert_No_Money == true){
		cout<<"您好，請選擇您要去的地方:";
		cout<<"\n";
		cout<<"1. (1) 工廠 (1 $/s)";
		cout<<"\n";
		cout<<"2. (2) 賭場";
		cout<<"\n";
		cout<<"3. (3) 超商";
		cout<<"\n";
		cout<<"4. (4) 電影院";
		cout<<"\n";
		cout<<"5. (5) 睡覺(獲得1次精神加成 工作薪水x2)";
		cout<<"\n";
		cout<<"8. (9) 手動存檔並離開";
		cout<<"\n";
		cout<<"請輸入  : ";
		
		//input Decide
		cin >> Decide;
		
		//Judge User want go
		switch(Decide){
			case 1:{
				Work();
				return 0;
				break;
			}
			case 2:{
				Casino();
				return 0;
				break;
			}
			case 3:{
				SuperMarket();
				return 0;
				break;
			}
			case 4:{
				Cinema();
				return 0;
				break;
			}
			case 5:{
				//User Already Have User_State_Time
				if(User_State_Time != 0){
					//Clear Screen
					log_clear();
					
					//Ask User 
					cout<<"您還有精神加成，剩餘 " << User_State_Time << "次，確定需要睡覺?";
					cout<<"\n";
					cout<<"此動作會重置精神加成次數!";
					cout<<"\n";
					cout<<"1.(1) 睡唄";
					cout<<"\n";
					cout<<"2.(2) 取消";
					cout<<"\n";
					cout<<"請輸入  : ";
					
					//input Decide
					cin >> Decide;
					if(Decide == 2)break;
				}
				
				//Clear Screen
				log_clear();
					
				//Congratulations!
				
				//for loop,show user Sleep Animation
				int i=0;
				for(i=0;i<5;i++){
					cout<<"Z";
					sleep(1);
				}
				
				//Give User State
				User_State = "Spiritual_Lift_LV1";
				User_State_Time = 1;
				
				//Clear Screen
				log_clear();
				cout<<"你起床了!";
				sleep(2);
				break;
			}
			case 9:{
				//Exit Screen Save
				AutoSave();
				//Clear Screen
				log_clear();
				(isGuest = false)?cout<<"遊戲已經存檔!":cout<<"正在離開虛擬世界...";
				//wait 2 sec
				sleep(1);
				//exit
				login_Mode();
				return 0;
				break;
			}
			default:{
				HomeMenu();
				return 0;
				break;
			}
		}
		HomeMenu();
		return 0;
	}
}

//Want Login Guest or Account
int login_Mode(){
	//Clear Screen
	system("cls");
	
	//Check User Input,include to choice
	int Decide; 
	
	
	cout<<"您好，請選擇您的登入方式:";
	cout<<"\n";
	cout<<"1. (1) 使用 帳號 登入";
	cout<<"\n";
	cout<<"2. (2) 使用 訪客 登入";
	cout<<"\n";
	cout<<"3. (9) 離開此虛擬世界";
	cout<<"\n";
	cout<<"請輸入  : ";
		
	//input Decide
	cin >> Decide;
	
	
	switch(Decide){
		case 1:{
			//Reset User Money
			User_Money = 0;
			//Reset User Where
			User_Point = "家";
			//Reset User State
			User_State = "None";
			//Reset User State Time
			User_State_Time = 0;
			
			LoginAccount();
			return 0;
			break;
		}
		case 2:{
			//Guest Login
			isGuest = true;
			
			//Reset User Money
			User_Money = 0;
			//Reset User Where
			User_Point = "家";
			//Reset User State
			User_State = "None";
			//Reset User State Time
			User_State_Time = 0;
			
			//Go Menu
			HomeMenu();
			return 0;
			break;
		}
		case 9:{
			system("cls");
			cout<<"離開虛擬世界中...\n";
			sleep(1);
			return 0;
		}
		default:{
			login_Mode();
			return 0;
			break;
		}
	}
}



int LoginAccount(){
	//Clear Screen
	system("cls");
	
	//Set Account Array to loaclhost
	string account_array[1000] = {};
	string account_cache[4] = {"","","",""};
	
	//Read File 
	ifstream readFile ( "Account.HrTx" , ifstream::in ); 
		
	//Load File
	string Fileinput;
	while (readFile >> Fileinput) {};
		
	//Decode
	Fileinput = Decode(Decode(Fileinput));
	
	//Split Account
    char split_str[100000];
    strcpy(split_str, Fileinput.c_str());
    char *token = strtok(split_str, "`");
    while (token != NULL)
    {
        account_array[lengthFinder(account_array)] = token;
        token = strtok(NULL, "`");
    }
    
    //Login Account
	//Clear Screen
	system("cls");
	cout<<"請輸入您的帳號(取消登入請輸入0) :";
	cin>>Account.accountname;
	if(Account.accountname == "0"){
		login_Mode();
		return 0;
	}
	//Clear Screen
	system("cls");
	cout<<"請輸入您的密碼 :";
	cin>>Account.password;
	//Clear Screen
	system("cls");
	cout<<"登入中...";
	
	//Judge Login Complate
	bool login_OK = false;
	
	//Split Account information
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
	    
	    //Judge Information is Correct?
	    if(Account.accountname == account_cache[1]&&Account.password==account_cache[2]){
	    	login_OK = true;
	    	Account.username = account_cache[0];
	    	Account.money = account_cache[3];
		}
	}
	//Information Correct
	if(login_OK == true){
		
		//No Guest
		isGuest = false;
		//input Money
		User_Money = atoi(Account.money.c_str());
		
		system("cls");
		cout<<"登入中!正在進入虛擬世界!";
		
		//wait 2 sec
		sleep(2);
		
		//Go to Menu
		HomeMenu();
		return 0;
	}
	
	//Information Not Correct
	else{
		//Clear Screen
		system("cls");
		cout<<"登入失敗，請重新確認帳號密碼!";
		
		//wait 2 sec
		sleep(2);
		
		//Go Back to LoginScreen
		LoginAccount();
		return 0;
	}
}

//alert and bootloader
int StartGame(){	
	//Go to loginPage() 
	login_Mode();
	return 0;
}
