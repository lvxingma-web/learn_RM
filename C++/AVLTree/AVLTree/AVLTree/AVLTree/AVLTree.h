#pragma once

#include <iostream>

//实现AVL树
//保证左右子树高度差不大于1
//这边默认平衡因子是右-左
//首先AVL树需要控制平衡因子需要旋转，所以每个节点需要存自己的父节点，以及平衡因子
//实现增找、检查、高度


//旋转时SubLR节点的父亲记得链接
//判断条件里的=，==
//
template <class Key>
class AVLTreeNode {
public:
    AVLTreeNode(Key key) :
        _left(nullptr),
        _right(nullptr),
        _key(key),
        _parent(nullptr)
    {
    };

    ~AVLTreeNode() {};

    AVLTreeNode* _left;
    AVLTreeNode* _right;
    Key _key;
    int _bf = 0;
    AVLTreeNode* _parent;
};

//AVL树实现增查
//Insert：四种旋转方式，一边大：cur < parent < g ,单旋
//                      两边不同 ，双旋
template <class Key>
class AVLTree
{
public:
    AVLTree() :
        _root(nullptr)
    {
    };

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    ~AVLTree()
    {
        Destory(_root);
        _root = nullptr;
    }

    void Destory(AVLTreeNode<Key>* _root)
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
            _root = new AVLTreeNode<Key>(key);
            return true;
        }

        AVLTreeNode<Key>* cur = _root;
        AVLTreeNode<Key>* parent = nullptr;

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

        //需要注意父亲节点的平衡因子变化，如果是从0->1,-1 需要查爷节点
        //如果是从1，-1到0，结束
        //如果是从-1，1到2，需要旋转
        
        if (key < parent->_key)
        {
            cur = new AVLTreeNode<Key>(key);
            parent->_left = cur;
            
        }
        else if (key > parent->_key)
        {
            cur = new AVLTreeNode<Key>(key);
            parent->_right = cur;
        }
        else {
            return false;
        }

        cur->_parent = parent;

        while (parent)
        {
            parent->_bf += cur->_key < parent->_key ? -1 : 1;

            if (parent->_bf == 0)
            {
                break;
            }
            else if (parent->_bf == -1 || parent->_bf == 1)
            {
                cur = parent;
                parent = parent->_parent;
            }
            else
            {
                //旋转
                if (cur == parent->_left)
                {
                    if (cur->_bf == -1)
                        RotateR(parent);
                    else
                        RotateLR(parent);
                }
                if (cur == parent->_right)
                {
                    if (cur->_bf == 1)
                        RotateL(parent);
                    else
                        RotateRL(parent);
                }
                break;
            }

        }

        return true;
    }



    AVLTreeNode<Key>* Find(Key key)
    {
        AVLTreeNode<Key>* cur = _root;
        if (_root == nullptr)
        {
            return nullptr;
        }

        while (cur)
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
        AVLTreeNode<Key>* cur = _root;
        AVLTreeNode<Key>* parent = nullptr;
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
            AVLTreeNode<Key>* RightMin = cur->_right;
            AVLTreeNode<Key>* RightMinP = cur;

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

    void _InOrder(AVLTreeNode<Key>* _root)
    {
        if (_root == nullptr)
        {
            return;
        }

        _InOrder(_root->_left);
        std::cout << _root->_key << ' ';
        _InOrder(_root->_right);
    }

    int Height()
    {
        return _Height(_root);
    }

    int _Height(AVLTreeNode<Key>* _root)
    {
        if (_root == nullptr)
            return 0;
        
        return _Height(_root->_left) > _Height(_root->_right) ? _Height(_root->_left) + 1 : _Height(_root->_right) + 1;
    }

    bool IsBalanceTree()
    {
        return _IsBalanceTree(_root);
    }

    //O(nlogn)
    bool _IsBalanceTree(AVLTreeNode<Key>* root)
    {
        if (root == nullptr)
        {
            return true;
        }

        int bf = _Height(root->_right) - _Height(root->_left);

        if (abs(bf) >= 2)
        {
            
            return false;
        }

        if (bf != root->_bf)
        {
            return false;
        }
        
        return _IsBalanceTree(root->_right) && _IsBalanceTree(root->_left);
    }
private:
    //右单旋
    void RotateR(AVLTreeNode<Key>* parent)
    {
        AVLTreeNode<Key>* SubL = parent->_left;
        AVLTreeNode<Key>* SubLR = SubL->_right;

        parent->_left = SubLR;
        if (SubLR)
            SubLR->_parent = parent;
        SubL->_right = parent;
        if (parent->_parent == nullptr)
        {
            _root = SubL;
            SubL->_parent = nullptr;
        }
        else
        {
           if(parent == parent->_parent->_left)
           {
               parent->_parent->_left = SubL;
           }
           else 
           {
               parent->_parent->_right = SubL;
           }

        }
        SubL->_parent = parent->_parent;
        parent->_parent = SubL;
        
        parent->_bf = SubL->_bf = 0;
    }

    //左单旋
    void RotateL(AVLTreeNode<Key>* parent)
    {
        AVLTreeNode<Key>* SubR = parent->_right;
        AVLTreeNode<Key>* SubRL = SubR->_left;

        parent->_right = SubRL;
        if(SubRL)
            SubRL->_parent = parent;
        SubR->_left = parent;
        if (parent->_parent == nullptr)
        {
            _root = SubR;
            SubR->_parent = nullptr;
        }
        else
        {
            if (parent == parent->_parent->_left)
            {
                parent->_parent->_left = SubR;
            }
            else
            {
                parent->_parent->_right = SubR;
            }

        }
        SubR->_parent = parent->_parent;
        parent->_parent = SubR;

        parent->_bf = SubR->_bf = 0;
    }

    //双旋
    //左右旋
    void RotateLR(AVLTreeNode<Key>* parent)
    {
        AVLTreeNode<Key>* SubL = parent->_left;
        AVLTreeNode<Key>* SubLR = SubL->_right;

        //应先保存旧的平衡因子，旋转后平衡因子归零
        const int oldbf = SubLR->_bf;

        RotateL(SubL);
        RotateR(parent);

        //        a
        //     b      h      
        //  h     d
        //     h-1  h-1
        if (oldbf == 0)
        {
            SubL->_bf = 0;
            parent->_bf = 0;
        }
        else if (oldbf == -1)
        {
            SubL->_bf = 0;
            parent->_bf = 1;
        }
        else
        {
            SubL->_bf = -1;
            parent->_bf = 0;
        }


    }

    //左双旋
    //右左双旋
    void RotateRL(AVLTreeNode<Key>* parent)
    {
        AVLTreeNode<Key>* SubR = parent->_right;
        AVLTreeNode<Key>* SubRL = SubR->_left;


        //应先保存旧的平衡因子，旋转后平衡因子归零
        const int oldbf = SubRL->_bf;

        RotateR(SubR);
        RotateL(parent);

        //        a
        //     h      b      
        //        d       h
        //     h-1  h-1
        //可以再加上对SubRL的归零，这里上面实现的单旋会将SubRL归零所以没有加入
        if (oldbf == 0)
        {
            SubR->_bf = 0;
            parent->_bf = 0;
        }
        else if (oldbf == -1)
        {
            SubR->_bf = 1;
            parent->_bf = 0;
        }
        else
        {
            SubR->_bf = 0;
            parent->_bf = -1;
        }


    }
    AVLTreeNode<Key>* _root;
};


