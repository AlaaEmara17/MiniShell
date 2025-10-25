## you have command.cc command.h tokenizer.cc tokenizer.h you need compile them and link
## them to one object file called  : "myshell" 
## so we should run make , that will create our object myshell ,
## ./myshell should run your application 
## you have command.cc command.h tokenizer.cc tokenizer.h you need compile them and link
## them to one object file called  : "myshell" 
## so we should run make , that will create our object myshell ,
## ./myshell should run your application 
all:myshell

myshell:command.cc command.h tokenizer.cc tokenizer.h
	chmod +x command.cc
	chmod +x tokenizer.cc
	g++ command.cc tokenizer.cc -o myshell
	
run: myshell
	./myshell
clean : 	
	rm -f myshell