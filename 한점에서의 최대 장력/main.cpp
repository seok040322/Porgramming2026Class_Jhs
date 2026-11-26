#include <math.h>
#include <stdio.h>


double calc_mag(double f[3]) 
{
    double fx = f[0];
    double fy = f[1];
    double fz = f[2];
    return sqrt(fx * fx + fy * fy + fz * fz);
}


int find_max_cable(double mag[4], int n) 
{
    int idx[4] = {0, 1, 2, 3};
    int i, j, temp;

    for (i = 0; i < n - 1; i++) 
	{
        for (j = 0; j < n - 1 - i; j++) 
		{
            if (mag[idx[j]] < mag[idx[j + 1]]) 
			{
                temp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = temp;
            }
        }
    }
    return idx[0];
}

int main() {
    const char *strCableName[4] = {"Cable-1", "Cable-2", "Cable-3", "Cable-4"};
    double dArrCableForce[4][3] = 
	{
        {120.0, 50.0, -30.0},
        {-80.0, 140.0, 60.0},
        {45.0, -95.0, 110.0},
        {-60.0, -70.0, -150.0}
    };

    double mag[4];
    double sum_x = 0.0, sum_y = 0.0, sum_z = 0.0;
    double sum_vec[3];
    int i, max_idx;

    printf("%-9s %8s %8s %8s %8s\n", "Force", "Fx", "Fy", "Fz", "|F| [N]");

    for (i = 0; i < 4; i++) {
        double fx = dArrCableForce[i][0];
        double fy = dArrCableForce[i][1];
        double fz = dArrCableForce[i][2];

        mag[i] = calc_mag(dArrCableForce[i]);

        sum_x += fx;
        sum_y += fy;
        sum_z += fz;

        printf("%-9s %8.1f %8.1f %8.1f %8.1f\n", strCableName[i], fx, fy, fz, mag[i]);
    }

    sum_vec[0] = sum_x;
    sum_vec[1] = sum_y;
    sum_vec[2] = sum_z;

    max_idx = find_max_cable(mag, 4);

    printf("%-9s %8.1f %8.1f %8.1f %8.1f\n", "Resultant", sum_x, sum_y, sum_z, calc_mag(sum_vec));
    printf("Largest Force : %s (%.1f N)\n", strCableName[max_idx], mag[max_idx]);

    return 0;
}