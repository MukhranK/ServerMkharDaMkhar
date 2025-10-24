MYSQL* conn;
MYSQL_RES* res = { 0 };
MYSQL_RES* res1 = { 0 };
MYSQL_ROW row, row1;

const char* server = "localhost";
const char* user = "root";
const char* password = "Red1Sea2";
const char* database = "MkharDaMkhar";


//---------------------------------------------------
SOCKET s_server = 0, s_newclient = 0, s_client1 = 0, s_client2 = 0;
//---------------------------------------------------
fd_set allSockets = { 0 }, copio = { 0 };
TIMEVAL papuna = { 5,0 };
struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
//---------------------------------------------------
HANDLE threads[5];
//---------------------------------------------------


//---------------------------------------------------
char command[1024] = { 0 };
char command1[32] = { 0 };
char command2[256] = { 0 };
char spaCe1[15] = "  ";
char spaCe2[64] = "                                             ";
char ErroR[1] = {0};
char DonE[5] = "DONE";
//---------------------------------------------------
int i = 0, j = 0;
int orderscounter = 0;
int commandLeng = 0;
int threadcount = 0;
int cl_lenght;
int soketinomeri = 0;


char mysqlcommand[256] = { 0 };

int comLenght = 0;
int icommand = 0;
int jcommand = 0;
int lcommand = 0;
int kcommand = 0;
int swich = 0;


//-------------------------- Registration Commands --------------------------------------
char switchcounter[25] = { 0 };
const char userAlrExist[20] = "User Alredy Exist";
const char newAcCreate[20] = "New Account Created";
char userNameReg[35] = { 0 };
char mysqlRegcommand[128] = { 0 };
char mysqlRegcommandUserChek[128] = { 0 };
const char selectfromusername[256] = "SELECT * FROM varjishi WHERE user_name='%s'";

//------------------------------ Login Commands -----------------------------------------
char userPassword1[32] = { 0 };
char mysqlLogcommand[128] = { 0 };
const char userDontExist[32] = { 0 };
char userID[15] = { 0 };
int userId = 0;

//--------------------------------- ADD POSTS ------------------------------------------------------
char postCommand[700] = { 0 };
const char selectMyPosts[50] = "SELECT *FROM allposts WHERE user_id='%s'";

//-------------------------- SEND USERS POSTS FOR LISTBOX COMMANDS -------------------

char selectMypost[64] = { 0 };
char myPostid[10] = { 0 };
char myPostHeader[64] = { 0 };
char myPostLikes[10] = { 0 };
char sendMypostHeader[256] = { 0 };


//--------------------------------- TOP POSTEBIS GAMOTANA ----------------------------------------------------

char selectFromLikes[45] = { 0 };

//char myPostid[10] = { 0 };
//char myPostHeader[64] = { 0 };
//char myPostLikes[10] = { 0 };
//char sendMypostHeader[100] = { 0 };
int likeCounter = 0;

//-------------------------------------- POST LIKE --------------------------------------

const char insertLikedPost[128] = "INSERT INTO likedPosts VALUES('%s','%s','%s','%d')";
const char selecAllPost[128] = "SELECT * FROM allposts WHERE post_id='%s'";
const char updatelike[128] = "UPDATE allposts SET likes='%d' WHERE post_id='%s'";
const char updatelikedPosts[128] = "UPDATE likedPosts SET likes='%d' WHERE post_id='%s'";
char selectFromLikedPosts[128] = { 0 };
char likeUserId[15] = { 0 };
char likePostId[15] = { 0 };
char likerowId[15] = { 0 };
char likerowPHeader[64] = { 0 };
int likes = 0;

//--------------------------------------- LIKED POSTS BY ME ------------------------------

char selectfromlikedpost[64] = { 0 };
//char likePostId[15] = { 0 };
//char likerowId[15] = { 0 };
//char likerowPHeader[64] = { 0 };
//char useriddd[15] = { 0 };


//--------------------------------------- SHOW POSTS CONTENT -------------------------------

char showPostContent[512] = { 0 };


//-------------------------------------- TOP POSTS REFRESH --------------------

const char selectFromLikes1[45] = "SELECT * FROM allposts ORDER BY likes DESC";
char topPostId[64] = { 0 };
char topPostHeader[64] = { 0 };
char topPostLikes[64] = { 0 };

char refreshstr[15] = { 0 };

int refresh = 0;
int refresh1 = 5;
int refresh2 = 0;

//------------------------------------------ EDIT POST -------------------------------------------

char editPostContent1[700] = { 0 };
char editPostContent2[700] = { 0 };
const char selecAllPost1[128] = "SELECT * FROM allposts WHERE user_id='%s' AND post_id='%s'";
//char likeUserId[15] = { 0 };
//char likePostId[15] = { 0 };
char editPostLikes[20] = {0};
int editPostlikes = 0;


//------------------------------------------- UNLIKE POST---------------------------------

const char deletUnlikedPost[128] = "DELETE FROM likedPosts WHERE user_id='%s' AND post_id='%s'";




/*
MYSQL* conn;
MYSQL_RES* res = { 0 };
MYSQL_RES* res1 = { 0 };
MYSQL_ROW row, row1;

const char* server = "localhost";
const char* user = "root";
const char* password = "Red1Sea2";
const char* database = "ILIA";

conn = mysql_init(NULL);
if (!mysql_real_connect(conn, server, user, password, database, 0, NULL, 0))
{
	exit(1);
}

sprintf_s(commandsql, selectmypostss, likeid);      //VITREV POSTIS SATAURS
mysql_query(conn, commandsql);
res = mysql_use_result(conn);              //--------------   
if (row = mysql_fetch_row(res))
sprintf_s(postheader1, row[1]);
mysql_free_result(res);

sprintf_s(commandsql, selectfromuserpostid, iduser, likeid);  //USERPOSTIDSHI IWEREBA MOWONEBULI POSTEBI   
mysql_query(conn, commandsql);                //VAMOWMEB USERPOSTIDSHI TU WERIA 
res = mysql_use_result(conn);              //-------------
if (row = mysql_fetch_row(res))       //TU MOWONEBULI MAQVS AQ SHEVA
{
	MessageBoxA(0, "alredy liked", "alredy liked", 0);
	mysql_free_result(res);
	goto A;
}
mysql_free_result(res);          //TU MOWONEBULI AR MAQVS 
sprintf_s(commandsql, insertintouserpostid, iduser, likeid, postheader1); // CHAIWEREBA USERPOSTIDSHI
mysql_query(conn, commandsql);                              //-------------------
sprintf_s(commandsql, selectmypostss, likeid);      //POSTIS ID_IS SASHVALEBIT VITREV LIKEBIS GRAFAS 
mysql_query(conn, commandsql);                    //--------------
res = mysql_use_result(conn);                     //----------------
row = mysql_fetch_row(res);                       //----------------
sprintf_s(likestr, row[3]);                        //-----------------
like = atoi(likestr);                            //------------------  
like++;                                           //ERTIT VZRDI LIKEBIS RAODENOBAS 
mysql_free_result(res);
sprintf_s(commandsql, updatelike, like, likeid);  //POSTIS UPDATES VAKETEB GAZRDILI LIKE_IT
mysql_query(conn, commandsql);                    //---------------------------------

strcat_s(postheader1, space2);                  //mowonebuli postebis panjarashi gamomakvs rogorc ki moviwoneb posts
strcat_s(postheader1, postid2);                    //---
SendDlgItemMessageA(userq, 1100, LB_ADDSTRING, 0, (LPARAM)postheader1);  //----
A:
mysql_close(conn);



#include <iostream>
//#include <winsock.h>
#include <mysql.h>
#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <sys/types.h>
#include "mysqlcommands.cpp"

#pragma warning(disable : 4996)
//#pragma warning(suppress : 4996)
#pragma comment(lib,"ws2_32.lib")
//#define PORT 8080
using namespace std;

MYSQL* conn;
MYSQL_RES* res = { 0 };
MYSQL_RES* res1 = { 0 };
MYSQL_ROW row, row1;

const char* server = "localhost";
const char* user = "root";
const char* password = "Red1Sea2";
const char* database = "dato";

//const char str[32] = "46.49.40.189";

int main()
{
	WSADATA WSAData;
	WSAStartup(MAKEWORD(2, 0), &WSAData);
	SOCKET s_server = socket(AF_INET, SOCK_STREAM, 0);
	int err = { 0 };

	if (s_server == -1)
	{
		err = GetLastError();
		cout << "Socket creation failed" << endl;
		WSACleanup();
		return 0;
	}

	struct sockaddr_in server_addr;
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr("192.168.0.29");   // ("46.49.40.189")  ("192.168.0.29")
	server_addr.sin_port = htons(29294);
	if (bind(s_server, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
	{
		err = GetLastError();
		cout << "bind failed" << endl;
		closesocket(s_server);
		WSACleanup();
		return 0;
	}

	if (listen(s_server, 5) == -1)
	{
		cout << "listen failed" << endl;
		closesocket(s_server);
		WSACleanup();
	}

	struct sockaddr_in client_addr;
	memset(&client_addr, 0, sizeof(client_addr));
	int cl_lenght = sizeof(client_addr);



	SOCKET s_client = accept(s_server, (struct sockaddr*)&client_addr, &cl_lenght);
	if (s_client == -1)
	{
		cout << "accept failed" << endl;
		closesocket(s_server);
		closesocket(s_client);
		WSACleanup();
		return 0;
	}

	char command[1024];
	int recv_size = recv(s_client, command, 1024, 0);
	switch (recv_size)
	{
	case -1:
		cout << "recv failed" << endl;
		closesocket(s_server);
		closesocket(s_client);
		WSACleanup();
		return 0;
	case 0:
		cout << "close connect" << endl;
		closesocket(s_server);
		closesocket(s_client);
		WSACleanup();
		return 0;
	}
/*	if (sizeof(command) != 0)
	{
		conn = mysql_init(NULL);
		if (!mysql_real_connect(conn, server, user, password, database, 0, NULL, 0))
		{
			exit(1);
		}
		sprintf_s(mysqlcommand, command);
		mysql_query(conn, mysqlcommand);
		res = mysql_use_result(conn);
		mysql_free_result(res);
		mysql_close(conn);

		goto A;
	}
*/



//cout << command << endl;

//	char outbox[1024] = "Hello client";
//	if (send(s_client, outbox, strlen(outbox) + 1, 0) == -1)
/* {
		cout << "send failed" << endl;
		closesocket(s_server);
		closesocket(s_client);
		WSACleanup();
		return 0;
	}
*/







