hepsi: derle calistir

derle:
	g++ -I ./include/ -o ./lib/Shape.o -c ./src/Shape.cpp
	g++ -I ./include/ -o ./lib/Rectangle.o -c ./src/Rectangle.cpp
	g++ -I ./include/ -o ./lib/Triangle.o -c ./src/Triangle.cpp
	g++ -I ./include/ -o ./lib/Star.o -c ./src/Star.cpp
	g++ -I ./include/ -o ./lib/SekilDugum.o -c ./src/SekilDugum.cpp
	g++ -I ./include/ -o ./lib/SekilListesi.o -c ./src/SekilListesi.cpp
	g++ -I ./include/ -o ./lib/AnaDugum.o -c ./src/AnaDugum.cpp
	g++ -I ./include/ -o ./lib/AnaListe.o -c ./src/AnaListe.cpp
	g++ -I ./include/ -o ./lib/Ekran.o -c ./src/Ekran.cpp
	g++ -I ./include/ -o ./lib/Dosya.o -c ./src/Dosya.cpp
	g++ -I ./include/ -o ./bin/Test ./lib/Shape.o ./lib/Rectangle.o ./lib/Triangle.o ./lib/Star.o ./lib/SekilDugum.o ./lib/SekilListesi.o ./lib/AnaDugum.o ./lib/AnaListe.o ./lib/Ekran.o ./lib/Dosya.o ./src/main.cpp

calistir:
	./bin/Test