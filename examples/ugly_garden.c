int main()
{
	int a, b;
	unsigned c;

	a = 0;
	b = 2;
	c = -1;

another:
	--b;

	if (b > 0) {
		a = 2;

		b = b - 1;
	}

	while (a > 0) {
		c *= -3;

		if (c > 7)
			break;

		a = a - 1;
	}

fail:
	return 0;
}
