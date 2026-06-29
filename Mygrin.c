#include <windows.h>
#include <math.h>
#include <string.h>

/*
Written by Yujun
June 2026

Zemax GRIN DLL for an ellipsoid with parabolic gradient index.
Edge index = 1, center index = n0 (n0 <= 1).

Ellipsoid: (x/a)^2 + (y/b)^2 + (z/c)^2 = 1
Formula: n = 1 + (n0 - 1) * (1 - rn^2)   for rn <= 1
         n = 1                             for rn > 1
  where rn^2 = (x/a)^2 + (y/b)^2 + (z/c)^2
*/

int __declspec(dllexport) APIENTRY UserGrinDefinition(double *data);
int __declspec(dllexport) APIENTRY UserParamNames(char *data);
int __declspec(dllexport) APIENTRY UserParamScale(double *data, double scale);

BOOL WINAPI DllMain (HANDLE hInst, ULONG ul_reason_for_call, LPVOID lpReserved)
{
    return TRUE;
}

/* the data is stored as follows:
data[0]  = the total number of values in the passed data array
data[1]  = x
data[2]  = y
data[3]  = z
data[4]  = wavelength in um
data[5]  = millimeters per unit length
data[6]  = n (to be computed by the dll and returned)
data[7]  = n * dn/dx (to be computed by the dll and returned)
data[8]  = n * dn/dy (to be computed by the dll and returned)
data[9]  = n * dn/dz (to be computed by the dll and returned)
data[10] = parameter 1: n0 (center index)
data[11] = parameter 2: a (x semi-axis in lens units)
data[12] = parameter 3: b (y semi-axis in lens units)
data[13] = parameter 4: c (z semi-axis in lens units)
*/

int __declspec(dllexport) APIENTRY UserGrinDefinition(double *data)
{
    double x, y, z, index, n0, a, b, c;
    double rn2;  /* normalized distance squared: (x/a)^2 + (y/b)^2 + (z/c)^2 */

    n0 = data[10];
    a  = data[11];
    b  = data[12];
    c  = data[13];
    x  = data[1];
    y  = data[2];
    z  = data[3];

    rn2 = (x*x)/(a*a) + (y*y)/(b*b) + (z*z)/(c*c);

    if (rn2 <= 1.0 && a > 1e-12 && b > 1e-12 && c > 1e-12)
    {
        /* n = 1 + (n0 - 1) * (1 - rn^2) = n0 - (n0 - 1) * rn^2 */
        index = 1.0 + (n0 - 1.0) * (1.0 - rn2);

        /* n * dn/dx = n * (-2 * (n0 - 1) * x / a^2) */
        if (n0 != 1.0)
        {
            data[7] = index * (-2.0 * (n0 - 1.0) * x / (a * a));
            data[8] = index * (-2.0 * (n0 - 1.0) * y / (b * b));
            data[9] = index * (-2.0 * (n0 - 1.0) * z / (c * c));
        }
        else
        {
            data[7] = 0.0;
            data[8] = 0.0;
            data[9] = 0.0;
        }
    }
    else
    {
        /* outside ellipsoid */
        index = 1.0;
        data[7] = 0.0;
        data[8] = 0.0;
        data[9] = 0.0;
    }

    data[6] = index;

    return 0;
}


int __declspec(dllexport) APIENTRY UserParamNames(char *data)
{
    int i;

    i = (int)data[0];

    strcpy(data, "");

    if (i == 1) strcpy(data, "n0 (center)");
    if (i == 2) strcpy(data, "a (x semi-axis)");
    if (i == 3) strcpy(data, "b (y semi-axis)");
    if (i == 4) strcpy(data, "c (z semi-axis)");

    return 0;
}


int __declspec(dllexport) APIENTRY UserParamScale(double *data, double scale)
{
    /* n0 is dimensionless, no scaling needed */
    data[1] = data[1];
    /* a, b, c have length dimension, scale linearly */
    data[2] = data[2] * scale;
    data[3] = data[3] * scale;
    data[4] = data[4] * scale;

    return 0;
}
