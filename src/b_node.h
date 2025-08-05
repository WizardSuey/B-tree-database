#ifndef B_NODE_H
#define B_NODE_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

/*
 * формат представления узлов B-дерева
 *
 * Заголовок фиксированного размера, 
 * в котором указан тип узла (листовой или внутренний) и количество ключей 
 * 
 * Список указателей на дочерние узлы (применяется для внутренних узлов)
 * 
 * Перечень смещений, указывающих на каждую пару «ключ-значение»
 * 
 * Сжатые пары KV
 * 
 * | type | nkeys   | pointers   | offsets    | key-values
 * | 2B   | 2B      | nkeys * 8B | nkeys * 2B | ...
*/

#define BNODE_NODE 1 //* внутренние узлы без значений
#define BNODE_LEAF 2 //* конечные узлы со значениями

#define HEADER 4

/*
 * Формат пары «ключ-значение»
 * Сначала указываются длина, затем — данные
 * 
 * | klen | vlen | key | val |
 * | 2B   | 2B   | ... | ... |
*/

#define BTREE_PAGE_SIZE 4096
#define BTREE_MAX_KEY_SIZE 1000
#define BTREE_MAX_VAL_SIZE 3000

/* 
 * Базовый узел дерева 
*/
typedef struct BNode {
    uint8_t* data; //* указатель на данные
} BNode;

/*
 * Структура Неизменяегого B+ дерева
*/
typedef struct BTree {
    uint64_t* root;                 //* указатель (ненулевой номер страницы)
    //* обратные вызовы для управления страницами на диске
    BNode* (*get)(uint64_t*);       //* разыменование указателя
    uint64_t* (*_new)(BNode*);      //* выделение новой страницы
    void (*del)(uint64_t*);         //* освоюождение страницы

} BTree;

void initBTree();
uint16_t btype(BNode* node);
uint16_t nkeys(BNode* node);
void setHeader(BNode* node, uint16_t btype, uint16_t nkeys);
uint64_t* getPtr(BNode* node, uint16_t idx);
void setPtr(BNode* node, uint16_t idx, uint64_t* val);
uint16_t offsetPos(BNode* node, uint16_t idx);
uint16_t getOffset(BNode* node, uint16_t idx);
void setOffset(BNode* node, uint16_t idx, uint16_t offset);
uint16_t kvPos(BNode* node, uint16_t idx);
uint8_t* getKey(BNode* node, uint16_t idx);
uint8_t* getVal(BNode* node, uint16_t idx);

uint16_t nodeLookupLE(BNode* node, uint8_t* key);

#endif