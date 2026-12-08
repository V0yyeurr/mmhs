#include<iostream>
#include<fstream>
#include<string>
#include<cassert>
#include<stack>

const std::string keywords[] = {"int", "double", "float", "char", "if", "for", "while", "nadia", "hernandez","galindo"};
const std::string operations[] = {"+", "-", "*", "/", "&", "&&", "||", "|", "%", "++", "--"};

enum Type {
	ERR = -1,
	KEY = 1,
	ID = 2,
	NUM = 3,
	STR = 4,
	OP = 5
};

class Token{

private:
	Token* next;
	std::string content;
	Type type;

public:
	
	Token() {
		next = nullptr;
		type = ERR;
		content = content.empty();
	}

	Token(std::string content, Type type) {
		this->next = nullptr;
		this->content = content;
		this->type = type;
	}

	Token(std::string content) {
		this->next = nullptr;
		this->content = content;
		this->type = ERR;
	}

	Type get_type() {
		return this->type;
	}

	std::string get_content() {
		return this->content;
	}
	
	Token* get_next() {
		return this->next;
	}
	
	void set_next(Token* token){
		this->next = token;
	}
	
	void set_type(Type type){
		this->type = type;
	}

	void set_content(std::string content){
		this->content = content;
	}
	
	//debug
	void print_token() {
		std::cout << "content: " << content << "\ntype: " << type << "\nnext: " << next << "\n";
	}
};


class Stack {
private:
	Token* head;
	Token* tail;

public:
	Stack() {
		head = nullptr;
		tail = head;
	}
	
	void push_token(Token* t) {
		if(head == nullptr) {
			head = t;
			tail = head;
			return;
		}
		tail->set_next(t);
		tail = tail->get_next();
	}
	
	Token* pop_token(){
		if(!this->head) return nullptr;
		Token* aux = this->head;
		this->head = this->head->get_next();
		aux->set_next(nullptr);
		return aux;
	}
	
	Token* get_head() {
		return this->head;
	}

	Token* get_tail() {
		return this->tail;
	}
	
	void set_head(Token* head) {
		this->head = head;
	}
	
	void set_tail(Token* tail) {
		this->tail = tail;
	}

	//debug
	void print_stack() {
		Token* aux = head;
		while(aux != nullptr) {
			std::cout << "current: " << aux << "\n";
			aux->print_token();
			std::cout << "\n";
			aux = aux->get_next();
		}

	}
};

class Tokenizer {
public:
	
	
	Tokenizer() {
		tokens = new Stack;
	}
	
	Stack* get_tokens() {
		return this->tokens;
	}

	void push(Token* t) {
		if(!t) return;
		tokens->push_token(t);
	}
	
	Token* pop() {
		return tokens->pop_token();
	}

	Token* create_token(std::string content, Type type) {
		Token* new_token = new Token(content, type);
		return new_token;
	}
	
	//debug
	void print_tokens() {
		tokens->print_stack();
	}
	
	//TODO
	Stack* tokenize_next(std::string src) {
		std::string aux;
		for(int i = 0; i < src.length(); i++) {
			if(src[i] == ' ') {
				Token* new_token = tokenize(aux);
				push(new_token);
				aux.clear();
				continue;
			}if(src[i] == 39) {
				assert(0 && "imdying");
			}
			aux += src[i];
		}
		return get_tokens();
	}
	
private:

	Stack* tokens;

	bool is_keyword(std::string src) {
		for(int i = 0; i < sizeof(keywords)/sizeof(keywords[0]); i++) {
			if(src == keywords[i]) return true;
		}
		return false;
	}
	
	bool is_operation(std::string src) {
		for(int i = 0; i < sizeof(operations)/sizeof(operations[0]); i++) {
			if(src == operations[i]) return true;
		}
		return false;
	}
	
	bool is_number(std::string src) {
		for(char c: src) {
			if(!isdigit(c)) return false;
		}
		return true;
	}

	Token* tokenize(std::string src) {
		if(src.empty()) return create_token(src, ERR);
		if(isalpha(src.front()) || src.front() == '_') {
			if(is_keyword(src)) {
				return create_token(src, KEY);
			}else{
				for(int i = 0; i < src.length(); i++) {
					if(src[i] == ' ') return create_token(src, ERR);
					if(
					   i > 0 && src[i] != '_' && !isalpha(src[i]) &&
					   !isdigit(src[i])
					  ) return create_token(src, ERR);
				}
				return create_token(src, ID);
			}
		}else {
			// if(src.front() == 39){
			// 	if(src.back() == 39)
			// 		return create_token(src, STR);
			if(is_number(src)) {
				return create_token(src, NUM);
			}
			else if(is_operation(src)) {
				return create_token(src, NUM);
			}
		}
		return create_token(src, ERR);
	}
};

int main () {
	Tokenizer* s = new Tokenizer;
	std::string test = "'sabes que te amo?'";
	Stack* c = s->tokenize_next(test);
	c->print_stack();
	return 0;
}
