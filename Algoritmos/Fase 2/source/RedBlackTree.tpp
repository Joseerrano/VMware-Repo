#include "RedBlackTree.hpp"

template <typename DataType>
RBTreeNode<DataType>::RBTreeNode(const DataType &value, RBTreeNode<DataType> *parent, RBTreeNode<DataType> *left, RBTreeNode<DataType> *right, enum colors c)
    : key(value), parent(parent), left(left), right(right), color(c) {}

template <typename DataType>
RBTreeNode<DataType>::~RBTreeNode() {}

template <typename DataType>
DataType RBTreeNode<DataType>::getKey() const{ 
    return key; 
}

template <typename DataType>
RBTreeNode<DataType>* RBTreeNode<DataType>::getParent() const{ 
    return parent; 
}

template <typename DataType>
RBTreeNode<DataType>* RBTreeNode<DataType>::getLeft() const{ 
    return left; 
}

template <typename DataType>
RBTreeNode<DataType>* RBTreeNode<DataType>::getRight() const{ 
    return right; 
}

template <typename DataType>
void RBTreeNode<DataType>::setKey(DataType k){ 
    key = k; 
}

template <typename DataType>
void RBTreeNode<DataType>::setParent(RBTreeNode<DataType> *p){ 
    parent = p; 
}

template <typename DataType>
void RBTreeNode<DataType>::setLeft(RBTreeNode<DataType> *l){ 
    left = l; 
}

template <typename DataType>
void RBTreeNode<DataType>::setRight(RBTreeNode<DataType> *r){ 
    right = r; 
}

template <typename DataType>
void RBTreeNode<DataType>::setColor(enum colors newColor){ 
    color = newColor; 
}

template <typename DataType>
RBTree<DataType>::RBTree(){
    nil = new RBTreeNode<DataType>();
    nil->color = BLACK;
    nil->left = nil;
    nil->right = nil;
    nil->parent = nil;
    root = nil;
    succesful_remove_counter = 0;
}

template <typename DataType>
void RBTree<DataType>::destroy(RBTreeNode<DataType> *nodo){
  if (nodo == this->nil) return;

  std::stack<RBTreeNode<DataType>*> stack;
  stack.push(nodo);

  while (!stack.empty()) {
    RBTreeNode<DataType>* current = stack.top();
    stack.pop();

    if (current->getLeft() != this->nil)
      stack.push(current->getLeft());
    if (current->getRight() != this->nil)
      stack.push(current->getRight());
    
    delete current;
  }
}

template <typename DataType>
RBTree<DataType>::~RBTree(){
    destroy(root);
    delete nil;
}

template <typename DataType>
void RBTree<DataType>::insert(const DataType &value){
    RBTreeNode<DataType> *nodoAct = root;
    RBTreeNode<DataType> *padre = nil;

    bool encontrado = false;
    while(nodoAct != nil && !encontrado){
        padre = nodoAct;
        if(value == nodoAct->key){
            encontrado = true;     
        }
        else if(value < nodoAct->key){
            nodoAct = nodoAct->left;
        }
        else{
            nodoAct = nodoAct->right;
        }
    }

    if(!encontrado){
        RBTreeNode<DataType> *insertar = new RBTreeNode<DataType>(value);
        insertar->parent = padre;

        if(padre == nil){
            root = insertar;
        }
        else if(value < padre->key){
            padre->left = insertar;
        }
        else{
            padre->right = insertar;
        }
        insertar->left = nil;
        insertar->right = nil;
        insertar->color = RED;

        insertFixUp(insertar);
    }
}

template <typename DataType>
void RBTree<DataType>::insertFixUp(RBTreeNode<DataType>* nodo){
    while(nodo->parent != nil && nodo->parent->parent != nil && nodo->parent->color == RED){
        if(nodo->parent == nodo->parent->parent->left){
            RBTreeNode<DataType> *tio = nodo->parent->parent->right;
            if(tio->color == RED){
                nodo->parent->color = BLACK;
                tio->color = BLACK;
                nodo->parent->parent->color = RED;
                nodo = nodo->parent->parent;
            }
            else{
                if(nodo == nodo->parent->right){
                    nodo = nodo->parent;
                    leftRotate(nodo);
                }
                nodo->parent->color = BLACK;
                nodo->parent->parent->color = RED;
                rightRotate(nodo->parent->parent);
            }
        }
        else{
            RBTreeNode<DataType> *tio = nodo->parent->parent->left;
            if(tio->color == RED){
                nodo->parent->color = BLACK;
                tio->color = BLACK;
                nodo->parent->parent->color = RED;
                nodo = nodo->parent->parent;
            }
            else{
                if(nodo == nodo->parent->left){
                    nodo = nodo->parent;
                    rightRotate(nodo);
                }
                nodo->parent->color = BLACK;
                nodo->parent->parent->color = RED;
                leftRotate(nodo->parent->parent);
            }
        }
    }

    root->color = BLACK;
}


template <typename DataType>
void RBTree<DataType>::leftRotate(RBTreeNode<DataType> *nodo){
    RBTreeNode<DataType> *hijoDer = nodo->right;
    nodo->right = hijoDer->left;

    if(hijoDer->left != nil){
        hijoDer->left->parent = nodo;
    }
    hijoDer->parent = nodo->parent;
    if(nodo->parent == nil){
        root = hijoDer;
    }
    else if(nodo == nodo->parent->left){
        nodo->parent->left = hijoDer;
    }
    else{
        nodo->parent->right = hijoDer;
    }
    hijoDer->left = nodo;
    nodo->parent = hijoDer;
}

template <typename DataType>
void RBTree<DataType>::rightRotate(RBTreeNode<DataType> *nodo){
    RBTreeNode<DataType> *hijoIzq = nodo->left;
    nodo->left = hijoIzq->right;

    if(hijoIzq->right != nil){
        hijoIzq->right->parent = nodo;
    }
    hijoIzq->parent = nodo->parent;
    if(nodo->parent == nil){
        root = hijoIzq;
    }
    else if(nodo == nodo->parent->right){
        nodo->parent->right = hijoIzq;
    }
    else{
        nodo->parent->left = hijoIzq;
    }
    hijoIzq->right = nodo;
    nodo->parent = hijoIzq;
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getMinimum(const RBTreeNode<DataType> *rootOfSubtree) const{
    const RBTreeNode<DataType> *actual = rootOfSubtree;

    if(actual != nil){
        while(actual->left != nil){
            actual = actual->left;
        }
    }

    return const_cast<RBTreeNode<DataType>*>(actual);
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getMaximum(const RBTreeNode<DataType> *rootOfSubtree) const{
    const RBTreeNode<DataType> *actual = rootOfSubtree;

    if(actual != nil){
        while(actual->right != nil){
            actual = actual->right;
        }
    }
    return const_cast<RBTreeNode<DataType>*>(actual);
}

template <typename DataType>
void RBTree<DataType>::transplant(RBTreeNode<DataType> *nodoReemplazado, RBTreeNode<DataType> *nodoSustituto){
    if(nodoReemplazado->parent == nil){
        root = nodoSustituto;
    }
    else if(nodoReemplazado == nodoReemplazado->parent->left){
        nodoReemplazado->parent->left = nodoSustituto;
    }
    else{
        nodoReemplazado->parent->right = nodoSustituto;
    }
    nodoSustituto->parent = nodoReemplazado->parent;
}

template <typename DataType>
void RBTree<DataType>::remove(const DataType &value){
    RBTreeNode<DataType> *buscado = search(root, value);
    
    if(buscado != nil){
        RBTreeNode<DataType> *eliminar = buscado;
        enum colors colorEliminado = eliminar->color;
        RBTreeNode<DataType> *sucesorEliminado = nil;

        if(buscado->left == nil){
            sucesorEliminado = buscado->right;
            transplant(buscado, buscado->right);
        }
        else if(buscado->right == nil){
            sucesorEliminado = buscado->left;
            transplant(buscado, buscado->left);
        }
        else{
            eliminar = getMinimum(buscado->right);
            colorEliminado = eliminar->color;
            sucesorEliminado = eliminar->right;
            if(eliminar->parent == buscado){
                sucesorEliminado->parent = eliminar;
            }
            else{
                transplant(eliminar, eliminar->right);
                eliminar->right = buscado->right;
                eliminar->right->parent = eliminar;
            }
            transplant(buscado, eliminar);
            eliminar->left = buscado->left;
            eliminar->left->parent = eliminar;

            eliminar->color = (buscado->color);
        }
          if(colorEliminado == BLACK){
            deleteFixUp(sucesorEliminado);
        }   
        
        this->succesful_remove_counter++;
        delete buscado;  
    }
}

template <typename DataType>
void RBTree<DataType>::deleteFixUp(RBTreeNode<DataType> *victima){
    RBTreeNode<DataType> *hermanoVictima = nil;
    while(victima != root && victima->color == BLACK){
        if(victima == victima->parent->left){
            hermanoVictima = victima->parent->right;
            
            if(hermanoVictima->color == RED){
                hermanoVictima->color = BLACK;
                victima->parent->color = RED;                
                leftRotate(victima->parent);
                hermanoVictima = victima->parent->right;
            }
            if(hermanoVictima->left->color == BLACK && hermanoVictima->right->color == BLACK){
                hermanoVictima->color = RED;                victima = victima->parent;
            }
            else{
                if(hermanoVictima->right->color == BLACK){
                    hermanoVictima->left->color = BLACK;
                    hermanoVictima->color = RED;                    
                    rightRotate(hermanoVictima);
                    hermanoVictima = victima->parent->right;
                }
                hermanoVictima->color = (victima->parent->color);
                victima->parent->color = BLACK;
                hermanoVictima->right->color = BLACK;
                leftRotate(victima->parent);
                victima = root;
            }
        }
        else{
            hermanoVictima = victima->parent->left;
            if(hermanoVictima->color == RED){
                hermanoVictima->color = BLACK;
                victima->parent->color = RED;
                rightRotate(victima->parent);
                hermanoVictima = victima->parent->left;
            }
            if(hermanoVictima->left->color == BLACK && hermanoVictima->right->color == BLACK){
                hermanoVictima->color = RED;
                victima = victima->parent;
            }
            else{
                if(hermanoVictima->left->color == BLACK){
                    hermanoVictima->right->color = BLACK;
                    hermanoVictima->color = RED;
                    leftRotate(hermanoVictima);
                    hermanoVictima = victima->parent->left;
                }
                hermanoVictima->color = (victima->parent->color);
                victima->parent->color = BLACK;
                hermanoVictima->left->color = BLACK;
                rightRotate(victima->parent);
                victima = root;
            }
        }
    }
    victima->color = BLACK;
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::search(const RBTreeNode<DataType> *rootOfSubtree, const DataType &value) const{
    const RBTreeNode<DataType> *actual = rootOfSubtree;
    while(actual != nil && value != actual->key){        
        if(value < actual->key){
            actual = actual->left;
        }
        else{
            actual = actual->right;
        }
    }

    return const_cast<RBTreeNode<DataType>*>(actual);    
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getRoot() const{
    return root;
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getSuccessor(const RBTreeNode<DataType> *node) const{
    if(node->right != nil){
        return getMinimum(node->right);
    }
    else{
        const RBTreeNode<DataType> *actual = node;
        RBTreeNode<DataType> *y = node->parent;
        while(y != nil && actual == y->right){
            actual = y;
            y = y->parent;
        }
        return const_cast<RBTreeNode<DataType>*>(y);    
    }
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getNil() const{
    return nil;
}

    
