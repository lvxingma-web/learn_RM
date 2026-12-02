#pragma once
#include <iostream>

template <class Key>
class BSTreeNode {
public:
	BSTreeNode(Key key) :
		_left(nullptr),
		_right(nullptr),
		_key(key)
	{
	};

	~BSTreeNode() {};

	BSTreeNode* _left;
	BSTreeNode* _right;
	Key _key;
};

//实现二叉搜索树的增删查接口
//左子树小 右子树大
template <class Key>
class BSTree
{
public:
    BSTree() :
        _root(nullptr)
    {
    };

    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;

    ~BSTree()
    {
        Destory(_root);
        _root = nullptr;
    }

    void Destory(BSTreeNode<Key>* _root)
    {
        if (_root == nullptr)
        {
            return;
        }

        Destory(_root->_left);
        Destory(_root->_right);
        delete _root;

    }

    bool Insert(const Key& key)
    {
        if (_root == nullptr)
        {
            _root = new BSTreeNode<Key>(key);
            return true;
        }

        BSTreeNode<Key>* cur = _root;
        BSTreeNode<Key>* parent = nullptr;

        while (cur)
        {
            //新节点小于cur，往左走
            if (cur->_key > key)
            {
                parent = cur;
                cur = cur->_left;
            }
            else if (cur->_key < key)
            {
                parent = cur;
                cur = cur->_right;
            }
            else
            {
                return false;
            }
        }

        if (key < parent->_key)
        {
            parent->_left = new BSTreeNode<Key>(key);
        }
        else if (key > parent->_key)
        {
            parent->_right = new BSTreeNode<Key>(key);
        }

        return true;
    }

    

    BSTreeNode<Key>* Find(Key key)
    {
        BSTreeNode<Key>* cur = _root;
        if (_root == nullptr)
        {
            return nullptr;
        }

        while(cur)
        {
            if (cur->_key > key)
            {
                cur = cur->_left;
            }
            else if (cur->_key < key)
            {
                cur = cur->_right;
            }
            else
            {
                return cur;
            }
        }

        return nullptr;
    }

    void Erase(const Key& key)
    {
        if (_root == nullptr)
        {
            return;
        }
        BSTreeNode<Key>* cur = _root;
        BSTreeNode<Key>* parent = nullptr;
        while (cur)
        {
            if (key < cur->_key)
            {
                parent = cur;
                cur = cur->_left;
            }
            else if (key > cur->_key)
            {
                parent = cur;
                cur = cur->_right;
            }
            else {
                break;
            }
        }
        
        if (cur == nullptr)
        {
            return;
        }

        if (cur->_left == nullptr)
        {
            if (parent == nullptr)
            {
                _root = cur->_right;
            }
            else
            {
                if (cur == parent->_left)
                {
                    parent->_left = cur->_right;
                }
                else
                {
                    parent->_right = cur->_right;
                }
            }
            delete cur;
            return;
        }
        else if (cur->_right == nullptr)
        {
            if (parent == nullptr)
            {
                _root = cur->_left;
            }
            else
            {
                if (cur == parent->_left)
                {
                    parent->_left = cur->_left;
                }
                else
                {
                    parent->_right = cur->_left;
                }
            }
            delete cur;
            return;
        }
        //两边都不为空，找替代，找左边最大或者右边最小
        else
        {
            BSTreeNode<Key>* RightMin = cur->_right;
            BSTreeNode<Key>* RightMinP = cur;

            while (RightMin->_left)
            {
                RightMinP = RightMin;
                RightMin = RightMin->_left;
            }

            cur->_key = RightMin->_key;

            if (RightMinP->_left == RightMin)
                RightMinP->_left = RightMin->_right;
            else
                RightMinP->_right = RightMin->_right;
            
            delete RightMin;
            return;

//---------------------------------------------------------------
//             错误
            ////如果右边最小是cur的右孩子
            //if (RightMin == cur->_right)
            //{
            //    RightMin->_left = cur->_left;
            //    if (cur == parent->_left)
            //    {
            //        parent->_left = RightMin;
            //    }
            //    else
            //    {
            //        parent->_right = RightMin;
            //    }
            //    delete cur;
            //    return;
            //}
            ////不是右孩子
            //std::swap(cur->_key, RightMin->_key);
            //RightMinP->_left = RightMin->_right;
            //delete RightMin;
//---------------------------------------------------------------

        }
    };

    void InOrder()
    {
        _InOrder(_root);
        std::cout << std::endl;
    }

    void _InOrder(BSTreeNode<Key>* _root)
    {
        if (_root == nullptr)
        {
            return;
        }

        _InOrder(_root->_left);
        std::cout << _root->_key << ' ';
        _InOrder(_root->_right);
    }

private:
    BSTreeNode<Key>* _root;
};


