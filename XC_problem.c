int ncollisions(char **strs, get_hash_t f){
	int *result = calloc(INT_MAX, sizeof(int));
	if(!result) abort();

	while (**strs != '\0') { // Проверка нулевого символа в конце каждой строки
        result[f(*ptr)] += 1;
        strs++; // Переход к следующей строке
    }
	
	int count;
	for (int i = 0; i < INT_MAX; i++) {
		if (result[i] > 1) count += result[i] - 1;
	}

	free(result);
	return count;
}
