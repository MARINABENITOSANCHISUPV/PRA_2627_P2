#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;
        BSNode<T> *root;
	
	//Busqueda de elementos
	BSNode<T>* search(BSNode<T>* n, T e) const {
		if (n==nullptr) {
			throw runtime_error("No se encuentra el elemento");
		}

		if (e==n->elem){
			return n;
		}

		if (e<n->elem){
			return search(n->left, e);
		} else {
			return search(n->right, e);
		}
	}

	//Insercion de elementos
	BSNode<T>* insert(BSNode<T>* n, T e){

		if(n==nullptr){
                        return new BSNode<T>(e);
                }

		if(e==n-> elem){
			throw runtime_error("Ya existe el elemento");
		}
		
		if(e < n-> elem){
			n->left =  insert(n->left, e);
		} else {
			n->right = insert(n->right, e);
		}
	
		return n;
	}

	//Recorrido e impresion del arbol
	void print_inorder(ostream &out, BSNode<T>* n) const {
		if(n!=nullptr){
			print_inorder(out, n->left);
			out << n->elem << endl;
			print_inorder(out, n-> right);
		}
	}

	//Eliminacion de elementos
	BSNode<T>* remove(BSNode<T>* n, T e){
		if(n==nullptr){
			throw runtime_error("No se ha encontrado del elemento");
		} else if(n->elem < e){
			n->right = remove(n->right, e);
		} else if(n->elem > e){
			n->left = remove(n->left, e);
		} else {
			if(n->left != nullptr && n->right != nullptr) {
            			n->elem = max(n->left);
            			n->left = remove_max(n->left);
			} else {
            			BSNode<T>* aux = (n->left != nullptr) ? n->left : n->right;
            			delete n;
            			return aux;
        		}
		}
		return n;
	}

	T max(BSNode<T>* n) const {
    		if (n->right == nullptr) {
        		return n->elem;
    		} else {
        		return max(n->right);
    		}
	}

	BSNode<T>* remove_max(BSNode<T>* n) {
    		if (n->right == nullptr) {
        		BSNode<T>* aux = n->left;
        		delete n;
        		return aux;
    		}
    		else {
        		n->right = remove_max(n->right);
        		return n;
    		}
	}

	//Destruccion
	void delete_cascade(BSNode<T>* n){
		if(n != nullptr){
			delete_cascade(n->right);
			delete_cascade(n->left);
			delete n;
		}
	}

    public:
        
	//Creacion y tamanyo
	BSTree(){
                root = nullptr;
                nelem=0;
        }

        int size() const{
                return nelem;
        }

	//busqueda de elementos
	T search(T e) const {
		return search(root, e)->elem;
	}

	T operator[] (T e) const {
		return search(e);
	}

	//Insercion de elementos
	void insert(T e){
		root = insert(root, e);
		nelem++;
	}
	
	//Recorrido e impresion del arbol
	friend ostream& operator<<(ostream &out, const BSTree<T> &bst){
		bst.print_inorder(out, bst.root);
		return out;
	}

	//Eliminacion de elementos
	void remove(T e){
		root = remove(root, e);
		nelem--;
	}

	//Destruccion
	~BSTree(){
		delete_cascade(root);
	}
    
};

#endif
