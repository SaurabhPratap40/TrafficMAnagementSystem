#include<iostream>
using namespace std;
struct node{
	int data;
	node *next;
	node (int d){
		data=d;
		next=NULL;
	}
};
struct mystack{
	node *head;
	int sz;
	mystack(){
		head=NULL;
		sz=0;
	}
	void push(int x){
		node *temp=new node (x);
		temp->next=head;
		head=temp;
		sz++;
	}
	int pop(){
		if(head==NULL)
		return INT_MAX;
		int res=head->data;
		node *temp=head;
		head=head->next;
		delete (temp);
		sz--;
		return res;
	}
	int size(){
		return sz;
	}
	int peek(){
		if(head==NULL)
		return INT_MAX;
		return head->data;
	}
};
int main(){
	mystack s;
	s.push(5);
	s.push(10);
	s.push(15);
	cout<<s.pop()<<endl;
	cout<<s.peek()<<endl;
	cout<<s.size()<<endl;
	return 0;
}