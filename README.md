# Telephone Diary (C++)

A simple console-based contact manager written in C++. Stores contacts
(ID, Name, Address, Phone, Mobile, Email) in a binary file `phone.dat`.

## Features
- Add a new contact (rejects duplicate mobile numbers)
- Search a contact by name
- Search a contact by mobile number
- Display all contacts, sorted alphabetically by name
- Update a contact by ID
- Delete a contact by ID

## Build
```bash
g++ -std=c++17 -Wall -o diary main.cpp
```

## Run
```bash
./diary
```
