int calc_change(int n, int m, int *changes, int *V) { int i;
	if (n == 0) return 0;
	if (n< 0) return INT_MAX;
	if (V[n] != INT_MAX) return V[n];
	for (i = 0; i < m; ++i) {
		int CT = calc_change (n - changes[i], m, changes, V);
		if (CT == INT_MAX) continue;
		V[n] = min(V[n], CT + 1);
		return V[n];
	}
}
