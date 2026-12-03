#include "hash_tables.h"

/**
 * shash_table_create - creates a sorted hash table
 * @size: size of the array
 *
 * Return: pointer to the newly created sorted hash table, or NULL on failure
 */
shash_table_t *shash_table_create(unsigned long int size)
{
	shash_table_t *ht;
	unsigned long int i;

	if (size == 0)
		return (NULL);

	ht = malloc(sizeof(shash_table_t));
	if (ht == NULL)
		return (NULL);

	ht->size = size;
	ht->array = malloc(sizeof(shash_node_t *) * size);
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}

	for (i = 0; i < size; i++)
		ht->array[i] = NULL;

	ht->shead = NULL;
	ht->stail = NULL;
	return (ht);
}

/**
 * create_shash_node - allocates and initializes a new shash_node_t
 * @key: key string
 * @value: value string
 *
 * Return: pointer to new node, or NULL on failure
 */
shash_node_t *create_shash_node(const char *key, const char *value)
{
	shash_node_t *node;

	node = malloc(sizeof(shash_node_t));
	if (node == NULL)
		return (NULL);

	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		return (NULL);
	}

	node->value = strdup(value);
	if (node->value == NULL)
	{
		free(node->key);
		free(node);
		return (NULL);
	}

	node->next = NULL;
	node->sprev = NULL;
	node->snext = NULL;
	return (node);
}

/**
 * insert_sorted_node - inserts a node into the sorted doubly linked list
 * @ht: pointer to the sorted hash table
 * @node: pointer to the node to insert
 */
void insert_sorted_node(shash_table_t *ht, shash_node_t *node)
{
	shash_node_t *curr;

	if (ht->shead == NULL)
	{
		ht->shead = node;
		ht->stail = node;
		return;
	}

	curr = ht->shead;
	while (curr != NULL && strcmp(curr->key, node->key) < 0)
		curr = curr->snext;

	if (curr == ht->shead)
	{
		node->snext = ht->shead;
		ht->shead->sprev = node;
		ht->shead = node;
	}
	else if (curr == NULL)
	{
		node->sprev = ht->stail;
		ht->stail->snext = node;
		ht->stail = node;
	}
	else
	{
		node->snext = curr;
		node->sprev = curr->sprev;
		curr->sprev->snext = node;
		curr->sprev = node;
	}
}

/**
 * shash_table_set - adds or updates an element in a sorted hash table
 * @ht: pointer to the sorted hash table
 * @key: key string (cannot be empty)
 * @value: value string associated with the key
 *
 * Return: 1 on success, 0 on failure
 */
int shash_table_set(shash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	shash_node_t *curr, *new_node;
	char *val_copy;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
		{
			val_copy = strdup(value);
			if (val_copy == NULL)
				return (0);
			free(curr->value);
			curr->value = val_copy;
			return (1);
		}
		curr = curr->next;
	}

	new_node = create_shash_node(key, value);
	if (new_node == NULL)
		return (0);

	new_node->next = ht->array[index];
	ht->array[index] = new_node;
	insert_sorted_node(ht, new_node);
	return (1);
}

/**
 * shash_table_get - retrieves a value associated with a key
 * @ht: pointer to the sorted hash table
 * @key: key string to search for
 *
 * Return: value associated with key, or NULL if not found
 */
char *shash_table_get(const shash_table_t *ht, const char *key)
{
	unsigned long int index;
	shash_node_t *curr;

	if (ht == NULL || key == NULL || *key == '\0')
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
			return (curr->value);
		curr = curr->next;
	}
	return (NULL);
}

/**
 * shash_table_print - prints a sorted hash table using the sorted list
 * @ht: pointer to the sorted hash table
 */
void shash_table_print(const shash_table_t *ht)
{
	shash_node_t *curr;
	int printed = 0;

	if (ht == NULL)
		return;

	printf("{");
	curr = ht->shead;
	while (curr != NULL)
	{
		if (printed)
			printf(", ");
		printf("'%s': '%s'", curr->key, curr->value);
		printed = 1;
		curr = curr->snext;
	}
	printf("}\n");
}

/**
 * shash_table_print_rev - prints a sorted hash table in reverse order
 * @ht: pointer to the sorted hash table
 */
void shash_table_print_rev(const shash_table_t *ht)
{
	shash_node_t *curr;
	int printed = 0;

	if (ht == NULL)
		return;

	printf("{");
	curr = ht->stail;
	while (curr != NULL)
	{
		if (printed)
			printf(", ");
		printf("'%s': '%s'", curr->key, curr->value);
		printed = 1;
		curr = curr->sprev;
	}
	printf("}\n");
}

/**
 * shash_table_delete - deletes a sorted hash table
 * @ht: pointer to the sorted hash table
 */
void shash_table_delete(shash_table_t *ht)
{
	shash_node_t *curr, *temp;

	if (ht == NULL)
		return;

	curr = ht->shead;
	while (curr != NULL)
	{
		temp = curr->snext;
		free(curr->key);
		free(curr->value);
		free(curr);
		curr = temp;
	}
	free(ht->array);
	free(ht);
}
