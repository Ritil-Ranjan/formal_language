#include "sq_matrix.cpp"
#include "pair.cpp"
#include "map.cpp"
#include "short_forms.cpp"
#include "set_operations.cpp"
#define vvd vector <vd>
// #define vvvd vector <vvd>
#define Md matrix <double>
#define vMd vector <Md>
#define vN vector <neuron*>
#define vL vector <layer*>
class ANN;
class layer;

double sigmoid(double x){
    return 1 / (1 + exp(-x));
}
double sig_der(double x){
    return exp(-x) / pow((1 + exp(-x)), 2);
}
double ReLu(double x){
    if(x > 0) return x;
    else return 0;
}
double Re_der(double x){
    if(x > 0) return 1;
    else return 0;
}
class neuron{
    public:
    layer* curr;
    double bias;
    vd weights;
    neuron(layer* curr = nullptr, double bias = 0){
        this->bias = bias;
        this->curr = curr;
        layer* prev = nullptr;
        if(curr) prev = curr->prev;
        if(prev == nullptr) weights.resize(0);
        else weights.resize(prev->number);
    }
};
class layer{
    public:
    int curr;
    int number;
    vN neurons;
    layer* prev;
    layer* next;
    ANN* model;
    vd bias;
    Md weight;
    vd gbias;
    Md gweight;
    layer(double number, ANN* model, layer* prev = nullptr, layer* next = nullptr){
        this->model = model;
        this->number = number;
        this->prev = prev;
        this->next = next;
        neurons.resize(number);
        if(prev) bias.resize(number);
        else bias.resize(0);
        if(prev){
            weight.resize(number);
            int col = prev->number;
            for(int i=0; i<number; i++){
                weight[i].resize(col);
            }
        } else weight.resize(0);
        gbias = bias;
        gweight = weight;
    }  
};
class ANN{
    public:
    vL layers;
    vd input;
    vd output;
    int size;
    ANN(int size){
        this->size = size;
        layers.resize(size);
    }
    void weights_initialise(string type){
        if(type == "uniform"){
        }
    }
    void initialise(vd &input, vd &output){
        layers[0]->number = input.size();
        layers[size-1]->number = output.size();
        for(int i=0; i<size-1; i++){
            layers[i]->next = layers[i+1];
            layers[i+1]->prev = layers[i];
        }
        for(int i=0; i<size; i++){
            for(int j=0; j<layers[i]->number; j++){
                neuron* n1 = new neuron(layers[i]);
                n1->bias = layers[i]->bias[j];
                n1->weights = layers[i]->weight[j];
            }
        }
    }
    vvd forward_propagation(vd &input){
        vvd y(size, layers[0]->number);
        y[0] = input;
        for(int i=1; i<size; i++){
            y[i] = layers[i]->weight.dot(y[i-1]) + layers[i]->bias;
            for(int j=0; j<y[i].size(); j++){
                y[i][j] = sigmoid(y[i][j]);
            }
        }
        return y;
    }
    vMd back_propagation(vvd &y, vd& output){
        vMd y1(size, layers[0]->number);
        vd dl = output;
        for(int i=0; i<dl.size(); i++){
            dl[i] = 2 * (y[size - 1][i] - output[i]);
        }
        for(int i=0; i<size; i++){
            for(int i=0; i<layers[0]->weight.size(); i++){
                for(int j=0; j<layers[0]->weight[0].size(); j++){
                    
                }    
            }
            // for(int i=0; i<layers[0]->bias.size(); i++){
            //     layers[i]->gbias
            // }x
        }
    }
};

int main(){

}