#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {

private:
    int nelem;
    BSNode<T>* root;

    BSNode<T>* search(BSNode<T>* n, T e) const
    {
        if (n == nullptr)
        {
            throw std::runtime_error("Element not found!");
        }

        if (n->elem < e)
        {
            return search(n->right, e);
        }
        else if (n->elem > e)
        {
            return search(n->left, e);
        }
        else
        {
            return n;
        }
    }

    BSNode<T>* insert(BSNode<T>* n, T e)
    {
        if (n == nullptr)
        {
            return new BSNode<T>(e);
        }

        if (n->elem == e)
        {
            throw std::runtime_error("Duplicated element!");
        }
        else if (n->elem < e)
        {
            n->right = insert(n->right, e);
        }
        else
        {
            n->left = insert(n->left, e);
        }

        return n;
    }

    void print_inorder(std::ostream& out,
                       BSNode<T>* n) const
    {
        if (n != nullptr)
        {
            print_inorder(out, n->left);
            out << n->elem << " ";
            print_inorder(out, n->right);
        }
    }

    T max(BSNode<T>* n) const
    {
        if (n == nullptr)
        {
            throw std::runtime_error("Element not found!");
        }

        if (n->right != nullptr)
        {
            return max(n->right);
        }

        return n->elem;
    }

    BSNode<T>* remove_max(BSNode<T>* n)
    {
        if (n->right == nullptr)
        {
            BSNode<T>* aux = n->left;
            delete n;
            return aux;
        }

        n->right = remove_max(n->right);

        return n;
    }

    BSNode<T>* remove(BSNode<T>* n, T e)
    {
        if (n == nullptr)
        {
            throw std::runtime_error("Element not found!");
        }

        if (n->elem < e)
        {
            n->right = remove(n->right, e);
        }
        else if (n->elem > e)
        {
            n->left = remove(n->left, e);
        }
        else
        {
            if (n->left != nullptr &&
                n->right != nullptr)
            {
                n->elem = max(n->left);
                n->left = remove_max(n->left);
            }
            else
            {
                BSNode<T>* aux;

                if (n->left != nullptr)
                {
                    aux = n->left;
                }
                else
                {
                    aux = n->right;
                }

                delete n;

                return aux;
            }
        }

        return n;
    }

    void delete_cascade(BSNode<T>* n)
    {
        if (n != nullptr)
        {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:
    BSTree() : nelem(0), root(nullptr)
    {
    }

    ~BSTree()
    {
        delete_cascade(root);
    }

    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;

    int size() const
    {
        return nelem;
    }

    T search(T e) const
    {
        return search(root, e)->elem;
    }

    T operator[](T e) const
    {
        return search(e);
    }

    void insert(T e)
    {
        root = insert(root, e);
        nelem++;
    }

    void remove(T e)
    {
        root = remove(root, e);
        nelem--;
    }

    friend std::ostream& operator<<(std::ostream& out,
                                    const BSTree<T>& bst)
    {
        bst.print_inorder(out, bst.root);
        return out;
    }
};

#endif
