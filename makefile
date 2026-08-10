# CSC1021/simpleshell
bin/simpleshell: src/main.c src/utils.c src/utils.h
	gcc -Wall src/main.c src/utils.c -o bin/simpleshell


#Niall Carrick 
#I acknowledge the DCU Academic Integrity Policy
