hepsi: derle calistir

derle:
	gcc -I ./include/ -o ./lib/Gezegen.o -c ./src/Gezegen.c
	gcc -I ./include/ -o ./lib/BuzDeviGezegen.o -c ./src/BuzDeviGezegen.c
	gcc -I ./include/ -o ./lib/GazDeviGezegen.o -c ./src/GazDeviGezegen.c
	gcc -I ./include/ -o ./lib/KayacGezegen.o -c ./src/KayacGezegen.c
	gcc -I ./include/ -o ./lib/CuceGezegen.o -c ./src/CuceGezegen.c
	gcc -I ./include/ -o ./lib/GezegenListesi.o -c ./src/GezegenListesi.c
	gcc -I ./include/ -o ./lib/Kisi.o -c ./src/Kisi.c
	gcc -I ./include/ -o ./lib/Kisilist.o -c ./src/Kisilist.c
	gcc -I ./include/ -o ./lib/UzayAraci.o -c ./src/UzayAraci.c
	gcc -I ./include/ -o ./lib/UzayAraciList.o -c ./src/UzayAraciList.c
	gcc -I ./include/ -o ./lib/UzayAraciServisi.o -c ./src/UzayAraciServisi.c
	gcc -I ./include/ -o ./lib/GezegenServisi.o -c ./src/GezegenServisi.c
	gcc -I ./include/ -o ./lib/KisiServisi.o -c ./src/KisiServisi.c
	gcc -I ./include/ -o ./lib/DosyaOkuma.o -c ./src/DosyaOkuma.c
	gcc -I ./include/ -o ./lib/Zaman.o -c ./src/Zaman.c
	gcc -I ./include/ -o ./lib/KonsolArayuzu.o -c ./src/KonsolArayuzu.c
	gcc -I ./include/ -o ./lib/VeriBaslatici.o -c ./src/VeriBaslatici.c
	gcc -I ./include/ -o ./lib/Simulasyon.o -c ./src/Simulasyon.c

	gcc -I ./include/ -o ./bin/UzaySimulasyonu ./lib/Gezegen.o ./lib/BuzDeviGezegen.o ./lib/GazDeviGezegen.o ./lib/KayacGezegen.o ./lib/CuceGezegen.o ./lib/GezegenListesi.o ./lib/Kisi.o ./lib/Kisilist.o ./lib/UzayAraci.o ./lib/UzayAraciList.o ./lib/UzayAraciServisi.o ./lib/GezegenServisi.o ./lib/KisiServisi.o ./lib/DosyaOkuma.o ./lib/Zaman.o ./lib/KonsolArayuzu.o ./lib/VeriBaslatici.o ./lib/Simulasyon.o ./src/Program.c

calistir:
	./bin/UzaySimulasyonu