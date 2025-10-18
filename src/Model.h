#ifndef MODEL_H
#define MODEL_H 

#include <cmath>

#include "Util.h"

class Model{
    private:
        int Nx;          // Pontos na direção x
        int Ny;          // Pontos na direção y
        double Lx;     // Tamanho do domínio em x
        double Ly;     // Tamanho do domínio em y
        double h; // Espaçamento espacial
        double T;      // Tempo final
        double dt;       // Passo temporal
        int Nt; // Passos temporais
        Util util; // Classe de utilitarios
        double **R0; // Gado (tempo n)
        double **R1; // Gado (tempo n+1)
        double **M0; // Mosca (tempo n)
        double **M1; // Mosca (tempo n+1)
        double **B0; // Besouro (tempo n)
        double **B1; // Besouro (tempo n+1)
            
        
        // Parâmetros do modelo
        double lambda_R;   // Taxa de crescimento do gado
        double mu_A;      // Taxa de abate do gado
        double mu_RM;     // Coeficiente de interação gado-mosca
        double alpha_M;    // Coeficiente de difusão da mosca
        double v;          // Velocidade de advecção (isotrópica)
        double lambda_M;   // Taxa de crescimento da mosca
        double rho;        // Parâmetro de capacidade de suporte
        double mu_MB;     // Coeficiente de predação besouro-mosca
        double mu_MR;     // Coeficiente de benefício mosca-gado
        double alpha_B;    // Coeficiente de difusão do besouro
        double lambda_B;  // Taxa de crescimento do besouro
        double k_B;        // Capacidade de suporte do besouro
        double mu_RB;     // Coeficiente de benefício gado-besouro
        double R_inicial; // População inicial de gado (res bovina)
        double M_inicial; // População inicial de moscas
        double B_inicial; // População inicial de besouros

    public:
        // Construtor
        Model(double R_inicial, double M_inicial, double B_inicial, int Nx, int Ny, double Lx, double Ly, double T, double dt, double lambda_R, double mu_A, double mu_RM, double alpha_M, double v, double lambda_M, double rho, double mu_MB, double mu_MR, double alpha_B, double lambda_B, double k_B, double mu_RB) {
            // Inicialização dos parâmetros espaciais e temporais
            this -> Nx = Nx;
            this -> Ny = Ny;
            this -> Lx = Lx;
            this -> Ly = Ly;
            this -> h = Lx / (Nx - 1);
            this -> T = T;
            this -> dt = dt;
            this -> Nt = (int) T / dt; // Cálculo do número de passos
            
            // Inicialização dos parâmetros do modelo
            this -> lambda_R = lambda_R;
            this -> mu_A = mu_A;
            this -> mu_RM = mu_RM;
            this -> alpha_M = alpha_M;
            this -> v = v;
            this -> lambda_M = lambda_M;
            this -> rho = rho;
            this -> mu_MB = mu_MB;
            this -> mu_MR = mu_MR;
            this -> alpha_B = alpha_B;
            this -> lambda_B = lambda_B;
            this -> k_B = k_B;
            this -> mu_RB = mu_RB;
            this -> R_inicial = R_inicial;
            this -> M_inicial = M_inicial;
            this -> B_inicial = B_inicial;
            util.setDim(Nx);
        }

        // Destrutor
        ~Model(){
            // Liberar memória alocada
            util.deleteMatrix(R0);
            util.deleteMatrix(R1);
            util.deleteMatrix(M0);
            util.deleteMatrix(M1);
            util.deleteMatrix(B0);
            util.deleteMatrix(B1);

            std::cout << "Destrutor chamado" << std::endl;
            std::cout << "Memória desalocada das matrizes!" << std::endl;
        }

        double phi(double dt) {
            double lambda = 0.5;  // Taxa característica
            return (1.0 - std::exp(-lambda * dt)) / lambda;
        }
    
        void inicializarModelo(){
            // Alocar memória para as matrizes usando a classe Util
            this -> R0 = util.alocarMemoriaMatriz(); // Gado (tempo n)
            this -> R1 = util.alocarMemoriaMatriz(); // Gado (tempo n+1)
            
            this -> M0 = util.alocarMemoriaMatriz(); // Mosca (tempo n)
            this -> M1 = util.alocarMemoriaMatriz(); // Mosca (tempo n+1)
            
            this -> B0 = util.alocarMemoriaMatriz(); // Besouro (tempo n)
            this -> B1 = util.alocarMemoriaMatriz(); // Besouro (tempo n+1)
            
            // Inicializar as populações
            double center_x = Lx / 2.0; // calcula o centro do domínio em x
            double center_y = Ly / 2.0; // calcula o centro do domínio em y

            // Parâmetro de dispersão
            double sigma = Lx / 10.0;
            
            for (int i = 0; i < Nx; i++) {
                for (int j = 0; j < Ny; j++) {
                    double x = i * h;
                    double y = j * h;
                    // distância associada a norma do máximo entre o centro da malha e o ponto atual
                    double dist = std::max(std::fabs(x - center_x), std::fabs(y - center_y));

                    std::cout << "Distância: " << dist << std::endl;
                    
                    // Distribuição inicial gaussiana para moscas e besouros, uniforme para gado
                    R0[i][j] = R_inicial;
                    M0[i][j] = M_inicial * std::exp(-(dist*dist)/(2*sigma*sigma)); 
                    B0[i][j] = B_inicial * std::exp(-(dist*dist)/(2*sigma*sigma));
                }
            }
        }

        void atualizarModelo(){
            // Atualizar gado (R)
            for (int i = 1; i < Nx-1; i++) {
                for (int j = 1; j < Ny-1; j++) {
                    double contato = mu_RM * M0[i][j];
                    double fator = lambda_R - mu_A - contato;
                    double den = 1.0 - phi(dt) * fator;
                    
                    if (den <= 1e-10 || std::isnan(den)) {
                        R1[i][j] = R0[i][j];
                    } else {
                        R1[i][j] = R0[i][j] / den;
                    }
                    R1[i][j] = std::max(R1[i][j], 0.0);
                }
            }

            // Atualizar besouro (B)
            for (int i = 1; i < Nx-1; i++) {
                for (int j = 1; j < Ny-1; j++) {
                    double difusao = alpha_B * (B0[i+1][j] + B0[i-1][j] + B0[i][j+1] + B0[i][j-1] - 4.0 * B0[i][j]) / (h*h);
                    
                    double crescimento = lambda_B * (1.0 - B0[i][j] / k_B);
                    double beneficio = mu_RB * R0[i][j];
                    double den = 1.0 - phi(dt) * (crescimento + beneficio);
                    
                    if (den <= 1e-10 || std::isnan(den)) {
                        B1[i][j] = B0[i][j];
                    } else {
                        B1[i][j] = (B0[i][j] + phi(dt) * difusao) / den;
                    }
                    B1[i][j] = std::max(B1[i][j], 0.0);
                }
            }
            
            // Atualizar mosca (M)
            for (int i = 1; i < Nx-1; i++) {
                for (int j = 1; j < Ny-1; j++) {
                    double difusao = alpha_M * (M0[i+1][j] + M0[i-1][j] + M0[i][j+1] + M0[i][j-1] - 4.0 * M0[i][j]) / (h*h);
                    
                    // Termo de advecção
                    double advec_x = v * (M0[i][j] - M0[i-1][j]) / h;
                    double advec_y = v * (M0[i][j] - M0[i][j-1]) / h;
                    double advec_total = advec_x + advec_y;
                    
                    double predacao = mu_MB * M0[i][j] * B1[i][j];
                    
                    double capacidadeSuporte = rho * R0[i][j];
                    if (capacidadeSuporte < 1e-10) capacidadeSuporte = 1e-10;
                    
                    double num = M0[i][j] + phi(dt) * (difusao - advec_total - predacao);
                    double crescimento = lambda_M * (1.0 - M0[i][j] / capacidadeSuporte);
                    double beneficio = mu_MR * R0[i][j];
                    double den = 1.0 - phi(dt) * (crescimento + beneficio);
                    
                    if (den <= 1e-10 || std::isnan(den)) {
                        M1[i][j] = M0[i][j];
                    } else {
                        M1[i][j] = num / den;
                    }
                    M1[i][j] = std::max(M1[i][j], 0.0);
                }
            }
            
                
            // Aplicar condições de contorno de von Neumann para todas as equações utilizando células virtuais implícitas
            // Fronteira superior e inferior
                for (int i = 0; i < Nx; i++) {
                    R1[i][0] = R1[i][1];
                    R1[i][Ny-1] = R1[i][Ny-2];
                    B1[i][0] = B1[i][1];
                    B1[i][Ny-1] = B1[i][Ny-2];
                    M1[i][0] = M1[i][1];
                    M1[i][Ny-1] = M1[i][Ny-2];
                }
                // Fronteira esquerda e direita
                for (int j = 0; j < Ny; j++) {
                    R1[0][j] = R1[1][j];
                    R1[Nx-1][j] = R1[Nx-2][j];
                    B1[0][j] = B1[1][j];
                    B1[Nx-1][j] = B1[Nx-2][j];
                    M1[0][j] = M1[1][j];
                    M1[Nx-1][j] = M1[Nx-2][j];
                }



            // Trocar ponteiros para a próxima iteração
            std::swap(R0, R1);
            std::swap(M0, M1);
            std::swap(B0, B1);
        }

        // Getters para parâmetros espaciais/temporais
        int getNx() { return Nx; }
        int getNy() { return Ny; }
        double getLx() { return Lx; }
        double getLy() { return Ly; }
        double getH() { return h; }
        double getT() { return T; }
        double getDt() { return dt; }
        int getNt() { return Nt; }

        // Getters para parâmetros do modelo
        double getLambdaR() { return lambda_R; }
        double getMuA() { return mu_A; }
        double getMuRM() { return mu_RM; }
        double getAlphaM() { return alpha_M; }
        double getV() { return v; }
        double getLambdaM() { return lambda_M; }
        double getRho() { return rho; }
        double getMuMB() { return mu_MB; }
        double getMuMR() { return mu_MR; }
        double getAlphaB() { return alpha_B; }
        double getLambdaB() { return lambda_B; }
        double getKB() { return k_B; }
        double getMuRB() { return mu_RB; }

        // Getters para matrizes
        double** getR0() { return R0; }
        double** getR1() { return R1; }
        double** getM0() { return M0; }
        double** getM1() { return M1; }
        double** getB0() { return B0; }
        double** getB1() { return B1; }

};

#endif