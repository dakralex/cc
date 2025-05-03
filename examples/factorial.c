int main(void) {
	int n;
	int i;
	int result;

	result = 1;
	n = 5;

	for (i = 1; i <= n; i = i + 1) {
		result = result * i;
	}

	return result; /* expected result = 120 */
}
