#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
using namespace std;

#include "/home/alumno.upv.es.mbensan1/Escritorio/W/PRA/Pract1/PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
	int max;
	ListLinked<TableEntry<V>>* table;
	int h(string key){
		int suma = 0;

		for (int i=0; i<key.length(); i++){
			suma += int(key.at(i));
		}
		return suma % max;
	}

    public:
        HashTable(int size){
		table = new ListLinked<TableEntry<V>>[size];
		max=size;
		n=0;
	}

	~HashTable(){
		delete[] table;
	}

	int capacity(){
		return max;
	}

	V operator[](string key){
		return search(key);
	}

	friend ostream& operator<<(ostream &out, const HashTable<V> &th){
		out << "Numero de entradas: " << th.n << endl;
        	out << "Capacidad: " << th.max << endl;

        	for (int i = 0; i < th.max; i++) {
            		out << "Cubeta " << i << ": ";

           	 	for (int j = 0; j < th.table[i].size(); j++) {
                		out << th.table[i].get(j);
            		}

            	out << endl;
        	}
		return out;	
	}

	//funciones dict.h
	
	void insert(string key, V value) override{
		int pos = h(key);

        	TableEntry<V> entry(key, value);
        	TableEntry<V> buscada(key);

        	if (table[pos].search(buscada) != -1) {
            		throw runtime_error("La clave ya existe");
        	}

        	table[pos].prepend(entry);
        	n++;
	}

	V search(string key) override{
		int pos = h(key);

        	TableEntry<V> buscada(key);

        	int posicion = table[pos].search(buscada);

        	if (posicion == -1) {
            		throw runtime_error("La clave no existe");
       		}

        	TableEntry<V> entry = table[pos].get(posicion);

        	return entry.value;
	}

	V remove(string key) override{
		int pos = h(key);
	
        	TableEntry<V> buscada(key);

        	int posicion = table[pos].search(buscada);

        	if (posicion == -1) {
        		throw runtime_error("La clave no existe");
        	}

        	TableEntry<V> entry = table[pos].remove(posicion);

        	n--;

        	return entry.value;
	}

	int entries() override {
        	return n;
    	}

        
};

#endif
