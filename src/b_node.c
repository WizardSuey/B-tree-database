#include "b_node.h"

void initBTree() {
    uint32_t nodelmax = HEADER + 8 + 2 + 4 + BTREE_MAX_KEY_SIZE + BTREE_MAX_VAL_SIZE;
    assert(nodelmax <= BTREE_PAGE_SIZE);
}

/* Заголовок */
/* 
 * возвращает тип узла дерева (BNODE_NODE или BNODE_LEAF), который хранится в первых двух байтах данных узла.
*/
uint16_t btype(BNode* node) {
    return *(uint16_t*)node->data;
}

/*
 * озвращает количество ключей в узле дерева, которое хранится в третьем и четвертом байтах данных узла.
*/
uint16_t nkeys(BNode* node) {
    return *(uint16_t*)(node->data + 2);
}

/*
 * устанавливает тип узла и количество ключей в узле дерева.
*/
void setHeader(BNode* node, uint16_t btype, uint16_t nkeys) {
    *(uint16_t*)node->data = btype;
    *(uint16_t*)(node->data + 2) = nkeys;
}
/* */

/* Указатели */
/*
 * возвращает указатель на значение в узле дерева по заданному индексу (idx). 
 * Функция сначала проверяет, что индекс не превышает количество ключей в узле (nkeys(node)), 
 * за затем возвращает значение, хранящееся в узле по заданному индексу.
*/
uint64_t* getPtr(BNode* node, uint16_t idx) {
    assert(idx <= nkeys(node));
    return (uint64_t*)(node->data + HEADER + 8 * idx);
}

/* 
 * устанавливает значение в узле дерева по заданному индексу (idx) в заданное значение (val). 
 * Функция сначала проверяет, что индекс меньше количества ключей в узле (nkeys(node)), 
 * а затем устанавливает значение, хранящееся в узле по заданному индексу, в заданное значение.
*/
void setPtr(BNode* node, uint16_t idx, uint64_t* val) {
    assert(idx < nkeys(node));
    *(uint64_t*)(node->data + HEADER + 8 * idx) = *val;
}
/* */

/* Смещения */
/*
 * возвращает позицию смещения для значения с индексом idx в узле дерева. 
 * Функция рассчитывает позицию смещения, исходя из размера заголовка узла (HEADER), 
 * количества ключей в узле (nkeys(node)) и индекса значения (idx)
*/
uint16_t offsetPos(BNode* node, uint16_t idx) {
    assert(1 <= idx && idx <= nkeys(node));
    return HEADER + 8*nkeys(node) + 2*(idx-1);
}

/*
 * возвращает значение смещения для значения с индексом idx в узле дерева. 
 * Если индекс idx равен 0, функция возвращает 0. 
 * В противном случае функция возвращает значение смещения, 
 * хранящееся в узле по позиции, рассчитанной функцией offsetPos
*/
uint16_t getOffset(BNode* node, uint16_t idx) {
    if (idx == 0) {
        return 0;
    }
    return *(uint16_t*)(node->data + offsetPos(node, idx));
}

/*
 * устанавливает значение смещения для значения с индексом idx в узле дерева. 
 * Функция устанавливает значение смещения, 
 * хранящееся в узле по позиции, рассчитанной функцией  offsetPos
*/
void setOffset(BNode* node, uint16_t idx, uint16_t offset) {
    *(uint16_t*)(node->data + offsetPos(node, idx)) = offset;
}
/* */

/* Ключ-Значение */
/*
 * возвращает позицию ключа-значения для значения с индексом idx в узле дерева. 
 * Позиция рассчитывается на основе размера заголовка узла (HEADER), 
 * количества ключей в узле (nkeys(node)) и индекса значения (idx) 
 */
uint16_t kvPos(BNode* node, uint16_t idx) {
    assert(idx <= nkeys(node));
    return HEADER + 8*nkeys(node) + 2*nkeys(node) + getOffset(node, idx);
}

/*
 * возвращает указатель на ключ для значения с индексом idx в узле дерева. 
 * Функция использует позицию ключа-значения, рассчитанную функцией kvPos, для доступа к ключу. 
 */
uint8_t* getKey(BNode* node, uint16_t idx) {
    assert(idx < nkeys(node));
    uint16_t pos = kvPos(node, idx);
    uint16_t klen = *(uint16_t*)(node->data + pos);
    return (uint8_t*)(node->data + pos + 4);
}

/*
 * возвращает указатель на значение для ключа с индексом idx в узле дерева. 
 * Функция использует позицию ключа-значения, рассчитанную функцией kvPos, для доступа к значению.
*/
uint8_t* getVal(BNode* node, uint16_t idx) {
    assert(idx < nkeys(node));
    uint16_t pos = kvPos(node, idx);
    uint16_t klen = *(uint16_t*)node->data + pos;
    uint16_t vlen = *(uint16_t*)node->data + pos + 2;
    return (uint8_t*)(node->data + pos + 4 + klen);
}

/*
 * возвращает общий размер всех ключей и значений в узле дерева. 
 * Функция использует позицию ключа-значения, рассчитанную функцией kvPos, 
 * для последнего ключа в узле дерева, чтобы определить общий размер всех ключей и значений.
*/
uint16_t nbytes(BNode* node) {
    return kvPos(node, nkeys(node));
}
/* */

/*
 * возвращает первый дочерний узел, диапазон которого пересекает ключ. (потомок[i] <= ключ)
*/
uint16_t nodeLookupLE(BNode* node, uint8_t* key) {

}