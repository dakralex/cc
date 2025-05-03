/*
  Example for while with nested if
*/
int main() {
    int a,x,y,z;
    int d,b;

    d=25;
    a=25;
    x=23;

    while (a==d) {
        if (a>x) {
            a=a-1;
            d=a;
        }
        else
            d=d+1;
    }

    // print(d); /* d==24 */
    return d; /* d == 24 */
}
