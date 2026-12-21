
#ifndef DATABASE_H
#define DATABASE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include <conio.h>

#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASS "Your Password"
#define DB_NAME "PollVotingDB"
#define DB_PORT 3306

extern MYSQL *conn;

int connectDatabase(void);
void closeDatabase(void);

void readLine(const char *message, char *buffer, size_t size);
int readInt(const char *message);
void readPassword(const char *message, char *password, size_t size);

void pauseScreen(void);
void clearScreen(void);

void dbEscape(const char *input, char *output);

#endif
