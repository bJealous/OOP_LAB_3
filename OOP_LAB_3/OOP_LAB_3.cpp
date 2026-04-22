#include <iostream>

using namespace std;

class Polynomial
{
private:
    int degree;
    double* coefficients;

public:
    Polynomial(int degreeValue = 0);
    Polynomial(const Polynomial& other);
    ~Polynomial();

    void setDegree(int degreeValue);
    void setCoefficient(int index, double value);
    int getDegree() const;
    double getCoefficient(int index) const;
    double calculate(double x) const;

    Polynomial& operator=(const Polynomial& other);
    double& operator[](int index);
    const double& operator[](int index) const;

    friend istream& operator>>(istream& in, Polynomial& polynomial);
    friend ostream& operator<<(ostream& out, const Polynomial& polynomial);
};

Polynomial::Polynomial(int degreeValue)
{
    if (degreeValue < 0)
    {
        degreeValue = 0;
    }

    degree = degreeValue;
    coefficients = new double[degree + 1];

    for (int i = 0; i <= degree; i++)
    {
        coefficients[i] = 0;
    }
}

Polynomial::Polynomial(const Polynomial& other)
{
    degree = other.degree;
    coefficients = new double[degree + 1];

    for (int i = 0; i <= degree; i++)
    {
        coefficients[i] = other.coefficients[i];
    }
}

Polynomial::~Polynomial()
{
    delete[] coefficients;
}

void Polynomial::setDegree(int degreeValue)
{
    if (degreeValue < 0)
    {
        degreeValue = 0;
    }

    delete[] coefficients;

    degree = degreeValue;
    coefficients = new double[degree + 1];

    for (int i = 0; i <= degree; i++)
    {
        coefficients[i] = 0;
    }
}

void Polynomial::setCoefficient(int index, double value)
{
    if (index < 0 || index > degree)
    {
        cout << "Index error." << endl;
        exit(1);
    }

    coefficients[index] = value;
}

int Polynomial::getDegree() const
{
    return degree;
}

double Polynomial::getCoefficient(int index) const
{
    if (index < 0 || index > degree)
    {
        cout << "Index error." << endl;
        exit(1);
    }

    return coefficients[index];
}

double Polynomial::calculate(double x) const
{
    double result = 0;
    double power = 1;

    for (int i = 0; i <= degree; i++)
    {
        result += coefficients[i] * power;
        power *= x;
    }

    return result;
}

Polynomial& Polynomial::operator=(const Polynomial& other)
{
    if (this != &other)
    {
        delete[] coefficients;

        degree = other.degree;
        coefficients = new double[degree + 1];

        for (int i = 0; i <= degree; i++)
        {
            coefficients[i] = other.coefficients[i];
        }
    }

    return *this;
}

double& Polynomial::operator[](int index)
{
    if (index < 0 || index > degree)
    {
        cout << "Index error." << endl;
        exit(1);
    }

    return coefficients[index];
}

const double& Polynomial::operator[](int index) const
{
    if (index < 0 || index > degree)
    {
        cout << "Index error." << endl;
        exit(1);
    }

    return coefficients[index];
}

istream& operator>>(istream& in, Polynomial& polynomial)
{
    int degreeValue;

    cout << "Enter degree: ";
    in >> degreeValue;
    polynomial.setDegree(degreeValue);

    for (int i = polynomial.degree; i >= 0; i--)
    {
        cout << "Enter coefficient for x^" << i << ": ";
        in >> polynomial.coefficients[i];
    }

    return in;
}

ostream& operator<<(ostream& out, const Polynomial& polynomial)
{
    bool first = true;

    for (int i = polynomial.degree; i >= 0; i--)
    {
        double value = polynomial.coefficients[i];

        if (value == 0)
        {
            continue;
        }

        if (!first)
        {
            if (value > 0)
            {
                out << " + ";
            }
            else
            {
                out << " - ";
            }
        }
        else if (value < 0)
        {
            out << "-";
        }

        double absoluteValue = value < 0 ? -value : value;

        if (i == 0)
        {
            out << absoluteValue;
        }
        else
        {
            if (absoluteValue != 1)
            {
                out << absoluteValue;
            }

            out << "x";

            if (i > 1)
            {
                out << "^" << i;
            }
        }

        first = false;
    }

    if (first)
    {
        out << 0;
    }

    return out;
}

int main()
{
    Polynomial first(3);
    first[0] = 5;
    first[1] = -2;
    first[2] = 0;
    first[3] = 1;

    Polynomial copied(first);
    Polynomial assigned;
    assigned = first;

    cout << "First polynomial: " << first << endl;
    cout << "Copied polynomial: " << copied << endl;
    cout << "Assigned polynomial: " << assigned << endl;
    cout << "Degree: " << first.getDegree() << endl;
    cout << "Coefficient for x^1: " << first[1] << endl;
    cout << "Value for x = 2: " << first.calculate(2) << endl;

    Polynomial input;
    cin >> input;
    cout << "Polynomial: " << input << endl;

    double x;
    cout << "Enter x: ";
    cin >> x;
    cout << "Value: " << input.calculate(x) << endl;

    return 0;
}
