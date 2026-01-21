#ifndef INVENTARIO_H
#define INVENTARIO_H

using namespace std;

class Inventario {
    private:
        int pociones = 3;
    
    public:

        int GetNumPociones();
        void SetNumPociones(int num);
};



#endif //INVENTARIO_H
