#ifndef DESCONTO_H
#define DESCONTO_H

class IDesconto {
public:
    virtual void aplicarDesconto() = 0;

    virtual ~IDesconto() {}
};

#endif