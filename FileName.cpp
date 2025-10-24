#define _CRT_NONSTDC_NO_DEPRECATE
#define _CRT_SECURE_NO_DEPRECATE  
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS




#include <iostream>
#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <sys/types.h>
#include <mysql.h>
#include "mysqlcommands.cpp"


using namespace std;

CRITICAL_SECTION criticalSection;

#pragma warning(disable : 4996)
//#pragma warning(suppress : 4996)
#pragma comment(lib,"ws2_32.lib")




	DWORD archeva(void* x)
{
	while (true)
	{
	//	s_client1[scl] = s_client;
		int selll = select(0, &allSockets, NULL, NULL, &papuna);
		s_client1 = allSockets.fd_array[1];
		
		recv(s_client1, command, 1000, 0);
		commandLeng =strlen(command);
		if (commandLeng != 0)
		cout << command << endl;
		Sleep(1);
	}
	return 0;
}

	DWORD mosmena(void* x)
	{
		while (true)
		{
			listen(s_server, 10);
		}
		return 0;
	}

	DWORD tankhmoba(void* x)
{
	while (true)
	{
	//	s_client = accept(s_server, (struct sockaddr*)&client_addr, &cl_lenght);
		s_newclient = accept(s_server, 0, 0);
		FD_SET(s_newclient, &allSockets);
	}	
	return 0;
}
//---------------------------------------------------
int main()
{
	
	conn = mysql_init(NULL);
	if (!mysql_real_connect(conn, server, user, password, database, 0, NULL, 0))
	{
		exit(1);
	}
	

	WSADATA WSAData;
	WSAStartup(MAKEWORD(2,2), &WSAData);
	s_server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	int err = { 0 };

	if (s_server == -1)
	{
		err = GetLastError();
//		cout << "Socket creation failed" << endl;
		WSACleanup();
		return 0;
	}
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr("192.168.0.29");
	server_addr.sin_port = htons(29294);
	if (bind(s_server, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
	{
		err = GetLastError();
//		cout << "bind failed" << endl;
		closesocket(s_server);
		WSACleanup();
		return 0;
	}
	listen(s_server, SOMAXCONN);

	memset(&client_addr, 0, sizeof(client_addr));
	cl_lenght = sizeof(client_addr);
	
	FD_SET(s_server, &allSockets);

//	threads[1] = CreateThread(0, 0, (PTHREAD_START_ROUTINE)archeva, 0, 0, 0);
//	threads[0] = CreateThread(0, 0, (PTHREAD_START_ROUTINE)tankhmoba, 0, 0, 0);
//	threads[0] = CreateThread(0, 0, (PTHREAD_START_ROUTINE)mosmena, 0, 0, 0);
//	copio = newClient;

	FD_ZERO(&copio);
	while(true)
	{
	A:
		copio = allSockets;
		orderscounter = select(0, &copio, nullptr, nullptr, nullptr);       // vitvli shemosul brdzanebebis raodenobas

			for(j=0; j< orderscounter; j++)
			{
				s_client1 = copio.fd_array[j];                                 // tu shemosuli brdzaneba aris serveris soketze
				if (s_client1 == s_server)									   // varegistrireb axal momxmarebels
				{															   // --------------------------------
					s_newclient = accept(s_server, nullptr, nullptr);          // --------------------------------
					FD_SET(s_newclient, &allSockets);                          // --------------------------------
					soketinomeri = s_newclient;                                // --------------------------------
					cout << "new connection "<<soketinomeri << "\n";
					int clcount = allSockets.fd_count;
					cout << "All_Users " << clcount << "\n";                   // --------------------------------
				}
				else
				{
					for (i = 0; i < orderscounter; i++)
					{                                                          // tu shemosuli brdzaneba ar aris serveris soketze
					//	memset(command, 0, sizeof(command));
						recv(s_client1, command, 512, 0);                      // aramed ukve daregistrirebuli soketze
						int sz = strlen(command);                              // vasruleb im brdzanebas rac moitxoves
						if (sz == 0)                                           // ----------------
						{                                                      // ----------------
							cout << "Disconect " << s_client1 << "\n";	       // ----------------
							memset(command, 0, sizeof(command));               // ----------------
							FD_CLR(s_client1, &allSockets);                    // ----------------
							int clcount = allSockets.fd_count;
							cout << "All_Users " << clcount << "\n";
							goto A;                                            // ----------------
						}	                                                   // ----------------
						else
						{
							comLenght = strlen(command);
							memset(switchcounter, 0, sizeof(switchcounter));
							while (command[icommand] != ']')
							{
								switchcounter[icommand] = command[icommand];
								icommand++;
							}
							
							swich = atoi(switchcounter);
						
							switch (swich)
							{
							case 1:    //------------------------------ REGISTRACIA --------------------------------
								Sleep(10);
								icommand++;
								while (command[icommand] != ']')
								{
									userNameReg[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								icommand++;
								while (command[icommand] != 0)
								{
									mysqlRegcommand[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								sprintf_s(mysqlRegcommandUserChek, selectfromusername, userNameReg);
								mysql_query(conn, mysqlRegcommandUserChek);
								res = mysql_use_result(conn);
								if ((row = mysql_fetch_row(res)) != 0)
								{
									send(s_client1, userAlrExist, strlen(userAlrExist) + 1, 0);
									mysql_free_result(res);
								}
								else
								{
									mysql_free_result(res);
									mysql_query(conn, mysqlRegcommand);
									send(s_client1, newAcCreate, strlen(newAcCreate) + 1, 0);
								}
								memset(command, 0, sizeof(command));
								memset(userNameReg, 0, sizeof(userNameReg));
								memset(mysqlRegcommand, 0, sizeof(mysqlRegcommand));
								memset(mysqlRegcommandUserChek, 0, sizeof(mysqlRegcommandUserChek));
								icommand = 0;
							jcommand = 0;
							lcommand = 0;
								break;
							case 2:			   //--------------------------------- LOGIN --------------------
								Sleep(1);
								icommand++;
								while (command[icommand] != 0)
								{
									mysqlLogcommand[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								mysql_query(conn, mysqlLogcommand);
								res = mysql_use_result(conn);
								if ((row = mysql_fetch_row(res)) != 0)
								{
									sprintf_s(userPassword1, row[2]);
									sprintf_s(userID, row[0]);
									send(s_client1, userPassword1, strlen(userPassword1) + 1, 0);
									Sleep(10);
									send(s_client1, userID, strlen(userID) + 1, 0);
									mysql_free_result(res);
								}
								else
								{
									mysql_free_result(res);
									send(s_client1, userDontExist, strlen(userDontExist) + 1, 0);
									Sleep(10);
									send(s_client1, "1", strlen("1") + 1, 0);
								}
								memset(command, 0, sizeof(command));
								memset(mysqlLogcommand, 0, sizeof(mysqlLogcommand));
								memset(userPassword1, 0, sizeof(userPassword1));
								memset(userID, 0, sizeof(userID));
								icommand = 0;
								jcommand = 0;
								break;
							case 3:            //---------------------------- ADD POSTS ----------------------------
								Sleep(10);
								icommand++;
								while (command[icommand] != ']')
								{
									userID[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								icommand++;
								while (command[icommand] != 0)
								{
									postCommand[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								mysql_query(conn, postCommand);	
								memset(postCommand, 0, sizeof(postCommand));
								sprintf_s(postCommand, selectMyPosts, userID);
								mysql_query(conn, postCommand);
								res = mysql_use_result(conn);
								while ((row = mysql_fetch_row(res)) != 0)
								{
									sprintf_s(myPostid, row[0]);
									sprintf_s(myPostHeader, row[1]);
									sprintf_s(myPostLikes, row[3]);
									sprintf_s(sendMypostHeader, myPostHeader);
									strcat_s(sendMypostHeader, spaCe1);
									strcat_s(sendMypostHeader, myPostLikes);
									strcat_s(sendMypostHeader, spaCe2);
									strcat_s(sendMypostHeader, myPostid);
									send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
									memset(sendMypostHeader, 0, sizeof(sendMypostHeader));
									Sleep(50);
								}
								Sleep(10);
								mysql_free_result(res);
								send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
								memset(selectMypost, 0, sizeof(selectMypost));
								memset(myPostid, 0, sizeof(myPostid));
								memset(myPostHeader, 0, sizeof(myPostHeader));
								memset(myPostLikes, 0, sizeof(myPostLikes));
								memset(postCommand, 0, sizeof(postCommand));
								memset(userID, 0, sizeof(userID));
								memset(command, 0, sizeof(command));
								icommand = 0;
								lcommand = 0;
								jcommand = 0;
								break;
							case 4:            //-------------------------- SEND USERS POSTS FOR LISTBOX ------------------
							//	Sleep(1);
								icommand++;
								while (command[icommand] != 0)
								{
									selectMypost[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								mysql_query(conn, selectMypost);
								res = mysql_use_result(conn);
								while ((row = mysql_fetch_row(res)) != 0)
								{
								//	Sleep(40);
									sprintf_s(myPostid, row[0]);
									sprintf_s(myPostHeader, row[1]);
									sprintf_s(myPostLikes, row[3]);
									sprintf_s(sendMypostHeader, myPostHeader);
									strcat_s(sendMypostHeader, spaCe1);
									strcat_s(sendMypostHeader, myPostLikes);
									strcat_s(sendMypostHeader, spaCe2);
									strcat_s(sendMypostHeader, myPostid);
									send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
									memset(sendMypostHeader, 0, sizeof(sendMypostHeader));
								//	cout << sendMypostHeader << "\n";
									Sleep(50);
								}
								Sleep(10);
								mysql_free_result(res);
								memset(command, 0, sizeof(command));
								memset(selectMypost, 0, sizeof(selectMypost));
								memset(myPostid, 0, sizeof(myPostid));
								memset(myPostHeader, 0, sizeof(myPostHeader));
								memset(myPostLikes, 0, sizeof(myPostLikes));
								icommand = 0;
								jcommand = 0;
							//	memset(sendMypostHeader, 0, sizeof(sendMypostHeader));
								send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
								
								break;
							case 5:           //--------------------------- TOP POSTEBIS GAMOTANA ------------------
							//	Sleep(1);
								icommand++;
								while (command[icommand] != 0)
								{
									selectFromLikes[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								mysql_query(conn, selectFromLikes);
								res = mysql_use_result(conn);
								while ((row = mysql_fetch_row(res)) != 0)
								{
								//	Sleep(40);
									sprintf_s(myPostid, row[0]);
									sprintf_s(myPostHeader, row[1]);
									sprintf_s(myPostLikes, row[3]);
									sprintf_s(sendMypostHeader, myPostHeader);
									strcat_s(sendMypostHeader, spaCe1);
									strcat_s(sendMypostHeader, myPostLikes);
									strcat_s(sendMypostHeader, spaCe2);
									strcat_s(sendMypostHeader, myPostid);
									send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
								//	cout << sendMypostHeader << "\n";
									Sleep(50);

									likeCounter++;
									if (likeCounter == 5)
										goto A1;

								}
							A1:
								Sleep(10);
								mysql_free_result(res);
								memset(command, 0, sizeof(command));
								memset(selectFromLikes, 0, sizeof(selectFromLikes));
								memset(myPostid, 0, sizeof(myPostid));
								memset(myPostHeader, 0, sizeof(myPostHeader));
								memset(myPostLikes, 0, sizeof(myPostLikes));
								memset(sendMypostHeader, 0, sizeof(sendMypostHeader));
								icommand = 0;
								jcommand = 0;
								likeCounter = 0;
								send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
								
								
								break;

							case 6:                    //------ SHOW LIKED POSTS --------
							//	Sleep(1);
								icommand++;
								while (command[icommand] != 0)
								{
									selectfromlikedpost[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								mysql_query(conn, selectfromlikedpost);
								res = mysql_use_result(conn);
								while ((row = mysql_fetch_row(res)) != 0)
								{
								//	Sleep(40);
									memset(command, 0, sizeof(command));
									sprintf_s(likerowPHeader, row[2]);
									sprintf_s(likerowId, row[3]);
									sprintf_s(likePostId, row[1]);
									sprintf_s(command, likerowPHeader);
									strcat_s(command, spaCe1);
									strcat_s(command, likerowId);
									strcat_s(command, spaCe2);
									strcat_s(command, likePostId);
									send(s_client1, command, strlen(command) + 1, 0);
									Sleep(50);
								}
								Sleep(10);
								memset(likePostId, 0, sizeof(likePostId));
								memset(likerowPHeader, 0, sizeof(likerowPHeader));
								memset(likerowId, 0, sizeof(likerowId));
								memset(command, 0, sizeof(command));
								memset(selectfromlikedpost, 0, sizeof(selectfromlikedpost));
								send(s_client1, command, strlen(command) + 1, 0);
								
							//	cout << selectfromlikedpost << "\n";
								icommand = 0;
								lcommand = 0;
								break;


							case 7:   //------------------------- LIKE POST --------------------------
								icommand++;
								while (command[icommand] != ']')
								{
									likeUserId[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								icommand++;
								while (command[icommand] != ']')
								{
									likePostId[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								icommand++;
								while (command[icommand] != 0)
								{
									selectFromLikedPosts[kcommand] = command[icommand];
									icommand++;
									kcommand++;
								}
								mysql_query(conn, selectFromLikedPosts);
								res = mysql_use_result(conn);
								if (row = mysql_fetch_row(res))
								{
									Sleep(100);
									send(s_client1, myPostid, strlen(myPostid) + 1, 0);
									mysql_free_result(res);
								}
								else
								{
									Sleep(100);
									mysql_free_result(res);
									sprintf_s(command2, selecAllPost, likePostId);
									mysql_query(conn, command2);
									res = mysql_use_result(conn);
									row = mysql_fetch_row(res);
									sprintf_s(likerowPHeader, row[1]);
									mysql_free_result(res);							
									sprintf_s(command2, insertLikedPost, likeUserId, likePostId, likerowPHeader, kcommand);
									mysql_query(conn, command2);
									memset(command2, 0, sizeof(command2));
									sprintf_s(command2, selecAllPost, likePostId);
									mysql_query(conn, command2);
									res = mysql_use_result(conn);                     
									row = mysql_fetch_row(res);                      
									sprintf_s(likerowId, row[3]);
									likes = atoi(likerowId);
									likes++;
									itoa(likes, likerowId, 10);
									mysql_free_result(res);
									memset(command2, 0, sizeof(command2));
									sprintf_s(command2, updatelike, likes, likePostId);
									mysql_query(conn, command2);
									memset(command2, 0, sizeof(command2));
									sprintf_s(command2, updatelikedPosts, likes, likePostId);
									mysql_query(conn, command2);
									memset(command2, 0, sizeof(command2));
									sprintf_s(command2, likerowPHeader);
									strcat_s(command2, spaCe1);
									strcat_s(command2, likerowId);
									strcat_s(command2, spaCe2);
									strcat_s(command2, likePostId);
									send(s_client1, command2, strlen(command2) + 1, 0);
								}								
								memset(command, 0, sizeof(command));
								memset(command2, 0, sizeof(command2));
								memset(likeUserId, 0, sizeof(likeUserId));
								memset(likePostId, 0, sizeof(likePostId));
								memset(selectFromLikedPosts, 0, sizeof(selectFromLikedPosts));
								icommand = 0;
								jcommand = 0;
								lcommand = 0;
								kcommand = 0;
								likes = 0;
								break;

							case 8:        //----------	SHOW POSTS CONTENT-----------
								icommand++;
								while (command[icommand] != 0)
								{
									showPostContent[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								mysql_query(conn, showPostContent);
								memset(showPostContent, 0, sizeof(showPostContent));
								res = mysql_use_result(conn);
								row = mysql_fetch_row(res);
								sprintf_s(showPostContent, row[2]);
								mysql_free_result(res);
								Sleep(100);
								send(s_client1, showPostContent, strlen(showPostContent) + 1, 0);
								memset(showPostContent, 0, sizeof(showPostContent));
								icommand = 0;
								lcommand = 0;
								break;

							case 9:                    //----- REFRESH TOP POSTS -----
								icommand++;
								while (command[icommand] != 0)
								{
									refreshstr[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
							//	cout << refreshstr << "\n";
								refresh2 = atoi(refreshstr);
								mysql_query(conn, selectFromLikes1);
								res = mysql_use_result(conn);
								refresh1 =refresh1 + refresh2;
								while (((row = mysql_fetch_row(res)) != 0) && refresh < refresh1)
								{
									Sleep(50);
									sprintf_s(topPostHeader, row[1]);
									sprintf_s(topPostLikes, row[3]);
									sprintf_s(topPostId, row[0]);
									sprintf_s(command,topPostHeader);
									strcat_s(command, spaCe1);
									strcat_s(command, topPostLikes);
									strcat_s(command, spaCe2);
									strcat_s(command, topPostId);
									send(s_client1, command, strlen(command) + 1, 0);
								//	Sleep(10);
								//	cout << command << "\n";

									refresh++;

								}
								Sleep(50);
								memset(command, 0, sizeof(command));
								send(s_client1, command, strlen(command) + 1, 0);
								refresh1 = 5;
								mysql_free_result(res);
								memset(refreshstr, 0, sizeof(refreshstr));
								refresh = 0;
								icommand = 0;
								lcommand = 0;
								break;

							case 10:        //-------------------- EDIT POST -----------------------

								icommand++;
								while (command[icommand] != ']')
								{
									likeUserId[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								icommand++;
								while (command[icommand] != ']')
								{
									likePostId[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								icommand++;
								while (command[icommand] != 0)
								{
									editPostContent1[kcommand] = command[icommand];
									icommand++;
									kcommand++;
								}
								sprintf_s(editPostContent2, selecAllPost1, likeUserId, likePostId);
								mysql_query(conn, editPostContent2);
								res = mysql_use_result(conn);
								row = mysql_fetch_row(res);
									sprintf_s(editPostLikes, row[3]);
								editPostlikes = atoi(editPostLikes);
								mysql_free_result(res);
								Sleep(100);
								if (editPostlikes < 10)
								{
									mysql_query(conn, editPostContent1);
									send(s_client1, DonE, strlen(DonE) + 1, 0);
								}
								else
									send(s_client1, ErroR, strlen(ErroR) + 1, 0);
								memset(editPostContent2, 0, sizeof(editPostContent2));
								memset(likeUserId, 0, sizeof(likeUserId));
								memset(likePostId, 0, sizeof(likePostId));
								memset(editPostLikes, 0, sizeof(editPostLikes));
								memset(command, 0, sizeof(command));
								memset(editPostContent1, 0, sizeof(editPostContent1));
								icommand = 0;
								jcommand = 0;
								lcommand = 0;
								kcommand = 0;
								break;

							case 11:                   //------ UNLIKE POST ---------
								icommand++;
								while (command[icommand] != ']')
								{
									likeUserId[lcommand] = command[icommand];
									icommand++;
									lcommand++;
								}
								icommand++;
								while (command[icommand] != 0)
								{
									likePostId[jcommand] = command[icommand];
									icommand++;
									jcommand++;
								}
								sprintf_s(command2, selecAllPost, likePostId);
								mysql_query(conn, command2);
								res = mysql_use_result(conn);
								row = mysql_fetch_row(res);
								sprintf_s(likerowId, row[3]);
								likes = atoi(likerowId);
								likes--;
								mysql_free_result(res);
								sprintf_s(command2, updatelike, likes, likePostId);
								mysql_query(conn, command2);
								memset(command2, 0, sizeof(command2));
								sprintf_s(command2, updatelikedPosts, likes, likePostId);
								mysql_query(conn, command2);
								memset(command2, 0, sizeof(command2));
								sprintf_s(command2, deletUnlikedPost, likeUserId, likePostId);
								mysql_query(conn, command2);
								memset(command2, 0, sizeof(command2));
								memset(command, sizeof(command), 0);
								memset(likerowId, sizeof(likerowId), 0);
								memset(likeUserId, 0, sizeof(likeUserId));
								memset(likePostId, 0, sizeof(likePostId));
								icommand = 0;
								lcommand = 0;
								jcommand = 0;
								break;
							}
						}
					}
				}
			}			
	}

	closesocket(s_server);
	WSACleanup();
	return 0;
}





//----------------------------------------------------------------------------------------------------------------------------

/*
int main()
{
	WSADATA WSAData;
	WSAStartup(MAKEWORD(2, 0), &WSAData);
	SOCKET s_server = socket(AF_INET, SOCK_STREAM, 0);
	int err = { 0 };

	if (s_server == -1)
	{
		err = GetLastError();
//		cout << "Socket creation failed" << endl;
		WSACleanup();
		return 0;
	}
	int lis = 0;
	struct sockaddr_in server_addr;
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr("192.168.0.29");   // ("46.49.40.189")  ("192.168.0.29")
	server_addr.sin_port = htons(29294);
	if (bind(s_server, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
	{
		err = GetLastError();
//		cout << "bind failed" << endl;
		closesocket(s_server);
		WSACleanup();
		return 0;
	}

	lis = listen(s_server, 5);

	if (listen(s_server, 5) == -1)
	{
//		cout << "listen failed" << endl;
		closesocket(s_server);
		WSACleanup();
	}

struct sockaddr_in client_addr;
memset(&client_addr, 0, sizeof(client_addr));
int cl_lenght = sizeof(client_addr);
char command[1024];
int qwe = 0;
SOCKET s_client;
int zxc = 0;
while (qwe <= 10)
{

	if (zxc < 2)
	{
		s_client = accept(s_server, (struct sockaddr*)&client_addr, &cl_lenght);
		
			if (s_client == -1)
			{
		//		cout << "accept failed" << endl;
				closesocket(s_server);
				closesocket(s_client);
				WSACleanup();
				return 0;
			}
		
		zxc++;
	}


	int recv_size = recv(s_client, command, 1024, 0);
		switch (recv_size)
			{
			case -1:
				//		cout << "recv failed" << endl;
				closesocket(s_server);
				closesocket(s_client);
				WSACleanup();
				return 0;
			case 0:
				//		cout << "close connect" << endl;
				closesocket(s_server);
				closesocket(s_client);
				WSACleanup();
				return 0;
			}
			if (sizeof(command) != 0)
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
	
	cout << command << endl;
	qwe++;
}
//	char outbox[1024] = "Hello client";
//	if (send(s_client, outbox, strlen(outbox) + 1, 0) == -1)
   {
		cout << "send failed" << endl;
		closesocket(s_server);
		closesocket(s_client);
		WSACleanup();
		return 0;
	}


A:
closesocket(s_server);
closesocket(s_client);
WSACleanup();
return 0;
}


*/


//------------------------------------------------------------------------------
/*

                                while ((row = mysql_fetch_row(res)) != 0)
								{
									sprintf_s(myPostid, row[0]);
									sprintf_s(myPostHeader, row[1]);
									sprintf_s(myPostLikes, row[3]);
									sprintf_s(sendMypostHeader, myPostHeader);
									strcat_s(sendMypostHeader, spaCe1);
									strcat_s(sendMypostHeader, myPostLikes);
									strcat_s(sendMypostHeader, spaCe2);
									strcat_s(sendMypostHeader, myPostid);
									send(s_client1, sendMypostHeader, strlen(sendMypostHeader) + 1, 0);
									cout << sendMypostHeader << "\n";
								}



#define _CRT_NONSTDC_NO_DEPRECATE
#define _CRT_SECURE_NO_DEPRECATE
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <sys/types.h>
#include <mysql.h>
#include "mysqlcommands.cpp"
using namespace std;

CRITICAL_SECTION criticalSection;

#pragma warning(disable : 4996)
//#pragma warning(suppress : 4996)
#pragma comment(lib,"ws2_32.lib")


MYSQL* conn;
MYSQL_RES* res = { 0 };
MYSQL_RES* res1 = { 0 };
MYSQL_ROW row, row1;

const char* server = "localhost";
const char* user = "root";
const char* password = "Red1Sea2";
const char* database = "MkharDaMkhar";


//---------------------------------------------------
char command[1024] = {0};
char command1[256] = { 0 };
char command2[256] = { 0 };
//---------------------------------------------------
int i = 0, j = 0;
int selcount = 0;
int commandLeng = 0;
int threadcount = 0;
int cl_lenght;
int soketinomeri = 0;
//---------------------------------------------------
SOCKET s_server = 0, s_client = 0, s_client1 = 0, s_client2 = 0;
//---------------------------------------------------
fd_set newClient = { 0 }, copio = { 0 };
TIMEVAL papuna = { 5,0 };
struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
//---------------------------------------------------
HANDLE threads[5];
//---------------------------------------------------

	DWORD archeva(void* x)
{
	while (true)
	{
	//	s_client1[scl] = s_client;
		int selll = select(0, &newClient, NULL, NULL, &papuna);
		s_client1 = newClient.fd_array[1];

		recv(s_client1, command, 1000, 0);
		commandLeng =strlen(command);
		if (commandLeng != 0)
		cout << command << endl;
		Sleep(1);
	}
	return 0;
}

	DWORD mosmena(void* x)
	{
		while (true)
		{
			listen(s_server, 10);
		}
		return 0;
	}

	DWORD tankhmoba(void* x)
{
	while (true)
	{
	//	s_client = accept(s_server, (struct sockaddr*)&client_addr, &cl_lenght);
		s_client = accept(s_server, 0, 0);
		FD_SET(s_client, &newClient);
	}
	return 0;
}
//---------------------------------------------------
int main()
{
	conn = mysql_init(NULL);
	if (!mysql_real_connect(conn, server, user, password, database, 0, NULL, 0))
	{
		exit(1);
	}


	WSADATA WSAData;
	WSAStartup(MAKEWORD(2, 0), &WSAData);
	s_server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	int err = { 0 };

	if (s_server == -1)
	{
		err = GetLastError();
//		cout << "Socket creation failed" << endl;
		WSACleanup();
		return 0;
	}
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr("192.168.0.29");   // ("46.49.40.189")  ("192.168.0.29")
	server_addr.sin_port = htons(29294);
	if (bind(s_server, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
	{
		err = GetLastError();
//		cout << "bind failed" << endl;
		closesocket(s_server);
		WSACleanup();
		return 0;
	}
	listen(s_server, SOMAXCONN);

	memset(&client_addr, 0, sizeof(client_addr));
	cl_lenght = sizeof(client_addr);

	FD_SET(s_server, &newClient);
//	threads[1] = CreateThread(0, 0, (PTHREAD_START_ROUTINE)archeva, 0, 0, 0);
//	threads[0] = CreateThread(0, 0, (PTHREAD_START_ROUTINE)tankhmoba, 0, 0, 0);
//	threads[0] = CreateThread(0, 0, (PTHREAD_START_ROUTINE)mosmena, 0, 0, 0);
//	copio = newClient;
	FD_ZERO(&copio);
	while(true)
	{
	A:
	//	memset(command, 0, sizeof(command));
		copio = newClient;
		selcount = select(0, &copio, nullptr, nullptr, nullptr);

			for(j=0; j<selcount; j++)
		{
			s_client1 = copio.fd_array[j];
			if (s_client1 == s_server)
			{
				s_client = accept(s_server, nullptr, nullptr);
				FD_SET(s_client, &newClient);
				soketinomeri = s_client;

				cout << "new connection "<<soketinomeri << "\n";
				itoa(soketinomeri, command1, 10);
				send(s_client, command1, strlen(command1) + 1, 0);
			}

			else
			{
				for (i = 0; i < selcount; i++)
				{
					recv(s_client1, command, 512, 0);
					int sz = strlen(command);
					if (sz == 0)
					{
						mysql_close(conn);
						FD_CLR(s_client1, &newClient);
						goto A;
					}
					mysql_query(conn, command);
					cout << command<<"\n";
				}
			}
		}
	}

	closesocket(s_server);
	closesocket(s_client);
	WSACleanup();
	return 0;
}

*/