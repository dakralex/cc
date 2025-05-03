int main(void) {
	int i;
	int gcd;
	int num1, num2;

	i = 1;
	while (i <= num1 && i <= num2) {
		if (num1 % i == 0 && num2 % i == 0)
			gcd = i;

		i = i + 1;
	}

	return gcd;
}

