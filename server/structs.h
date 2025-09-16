#pragma once

#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

struct tabls{
    string name;
    string colon_names;
    tabls* next = nullptr;
};

struct setting{
    string name;
    int tuples_limit;
    tabls* tabl_list = nullptr;
};

struct colons_node{
    string tabl;
    string colon;
    colons_node* next = nullptr;
};

struct str_node{
    string value;
    str_node* next = nullptr;
};

struct lines
{       
    string text;
    colons_node* colons = nullptr;
};

struct tabl_list{
    str_node* head = nullptr;
    void pushBack(string newVal){
        str_node* newTail = new str_node{newVal, nullptr};
        if(head == nullptr){
            head = newTail;
            return;
        }
        str_node* iter = head;
        while(iter->next != nullptr){
            iter = iter->next;
        }
        iter->next = newTail;

    }
};

struct int_node{
    int value;
    int_node* next;
};

struct int_list
{
    int_node* head = nullptr;
    void Push(int new_val){
        int_node* new_node = new int_node{new_val, head};
        head = new_node;
    }
    bool Consists(int val){
        int_node* runner = head;
        while (runner != nullptr){
            if(runner->value == val){
                return 1;
            }
            runner = runner->next;
        }
        return 0;
    }
};
