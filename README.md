# Lab14
Course: CPE-2600
Author: Brody Hyland

# Description

This project implements a basic banking application using TCP socket communication between a client and server. Users can access accounts, check balances, deposit money, and withdraw money.

New accounts are automatically created when an account number is entered. Each new account starts with a balance of $1,000.00.

# Building the Program

Run the following command in the project directory:

make

# Running the Program

Open a terminal and start the server:

./Server

Open a second terminal and start the client:

./Client

Enter an account number and select a banking command.

# Available Commands

balance – Display the current account balance

deposit <amount> – Deposit money

withdraw <amount> – Withdraw money

exit – Exit the application
