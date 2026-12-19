# PollVotingApp

# PROJECT REPORT
# POLITICAL PARTY VOTING SYSTEM

## 1. Abstract

The Political Party Voting System is a console-based software application developed using C programming language and MySQL database.

The main purpose of this project is to provide a simple system where voters can register, log in, view political parties, and cast their votes. The admin can manage political parties, view registered voters, and monitor election results.

The system stores voter information and voting records in a MySQL database.

## 2. Introduction

Voting is an important part of a democratic system. Managing voting information manually can be difficult and time-consuming.

The Political Party Voting System provides a computerized approach to managing voter registration, political parties, and voting results.

This project demonstrates how C programming can be connected with a MySQL database to develop a functional application.

## 3. Objectives

1. To develop a computerized voting application.
2. To provide voter registration and login.
3. To generate a unique Voter ID.
4. To allow voters to select a political party.
5. To prevent a voter from voting more than once.
6. To provide admin functionality for party management.
7. To display live election results.



## 5. Software Requirements

- Operating System: Windows
- Programming Language: C
- Database: MySQL
- IDE: Visual Studio Code
- Compiler: GCC
- MariaDB C Connector

## 6. Modules

### A. Admin Module
The admin module provides administrative access to the system.

Functions:
- Admin Login
- Add Party
- View Parties
- Update Party
- Delete Party
- View Voters
- View Election Results
- Logout

### B. Voter Module
The voter module allows users to participate in the voting process.

Functions:
- Voter Registration
- Voter Login
- View Political Parties
- Cast Vote
- View Results
- Logout

### C. Database Module
The database module handles communication between the C application and MySQL.

It stores:
- Admin information
- Voter information
- Political party information
- Voting records

### D. Voting Module
This module handles vote submission and prevents duplicate voting using a unique database constraint.

### E. Dashboard Module
The dashboard displays election results, including total votes and party-wise vote percentages.

## 7. Database Design

Database Name: PollVotingDB

| Table | Purpose |
|---|---|
| admins | Stores admin login information |
| users | Stores voter information |
| parties | Stores political party details |
| votes | Stores voting records |

## 8. Working of the Project

1. The application connects to the MySQL database.
2. The main menu displays Admin Login, Voter Registration, Voter Login, and Exit.
3. New voters register and receive an automatic Voter ID.
4. Registered voters log in using their Voter ID and password.
5. Voters view the available political parties.
6. A voter selects a party and confirms the vote.
7. The system saves the vote in the database.
8. The system prevents the same voter from voting again.
9. Admin can manage political parties and view election results.

## 9. Advantages

- Easy to use.
- Automatic voter ID generation.
- Database-based record management.
- Prevents duplicate voting.
- Displays live election results.
- Reduces manual record management.

## 10. Limitations

- The application is console-based.
- It is designed for educational purposes.
- It does not provide production-level ballot secrecy or security.
- Passwords are not securely hashed in the current demo version.

## 11. Future Scope

- Develop a graphical user interface.
- Add secure password hashing.
- Improve voter verification.
- Implement anonymous ballot storage.
- Add election scheduling.
- Generate downloadable election reports.

## 12. Conclusion

The Political Party Voting System successfully demonstrates how C programming and MySQL can be integrated to create a database-driven voting application.

The project implements voter registration, authentication, party management, vote submission, duplicate-vote prevention, and live result calculation.

It provides practical experience with programming, database connectivity, SQL operations, and modular software development.
