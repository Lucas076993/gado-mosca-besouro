#include <iomanip>
#include <chrono>
#include <string>

#include "Model.h"

// Função para escrever dados em formato CSV
void write_csv(const std::string& filename, double** data, int Nx, int Ny, double h) {
    std::ofstream file(filename, std::ios::app); // Modo append para não sobrescrever
    if (!file.is_open()) {
        std::cerr << "Erro ao abrir arquivo: " << filename << std::endl;
        return;
    }

    // Escreve os dados com precisão adequada
    file << std::fixed << std::setprecision(6);
    for (int i = 0; i < Nx; i++) {
        for (int j = 0; j < Ny; j++) {
            double x = i * h;
            double y = j * h;
            file << x << "," << y << "," << data[i][j] << "\n";
        }
    }

    file << std::endl; // Linha em branco entre os passos temporais
    file.close();
}

int main() {
    double tempoAcumulado = 0;

    const int Nx = 200;          // Pontos na direção x (0 a 100)
    const int Ny = 200;          // Pontos na direção y (0 a 100)
    const double Lx = 100.0;     // Tamanho do domínio em x
    const double Ly = 100.0;     // Tamanho do domínio em y
    const double T = 100.0;      // Tempo final
    const double dt = 0.01;       // Passo temporal
    const int Nt = (int) (T / dt); // Quantidade de passos temporais
    
    // Parâmetros do modelo
    const double lambda_R = 0.1;   // Taxa de crescimento do gado
    const double mu_A = 0.1;      // Taxa de abate do gado
    const double mu_RM = 0.09;     // Coeficiente de interação gado-mosca
    
    const double alpha_M = 0.1;    // Coeficiente de difusão da mosca
    const double v = 0.3;          // Velocidade de advecção (isotrópica)
    const double lambda_M = 0.2;   // Taxa de crescimento da mosca
    const double rho = 1.0;        // Parâmetro de capacidade de suporte
    const double mu_MB = 0.08;     // Coeficiente de predação besouro-mosca
    const double mu_MR = 0.09;     // Coeficiente de benefício mosca-gado
    
    const double alpha_B = 0.1;    // Coeficiente de difusão do besouro
    const double lambda_B = 0.15;  // Taxa de crescimento do besouro
    const double k_B = 1.0;        // Capacidade de suporte do besouro
    const double mu_RB = 0.00;     // Coeficiente de benefício gado-besouro
    double R_inicial = 10; // População inicial de gado (res bovina)
    double M_inicial = 5; // População inicial de moscas
    double B_inicial = 2; // População inicial de besouros
    
    Model model(R_inicial, M_inicial, B_inicial, Nx, Ny, Lx, Ly, T, dt, lambda_R, mu_A, mu_RM, alpha_M, v, lambda_M, rho, mu_MB, mu_MR, alpha_B, lambda_B, k_B, mu_RB);
    
    // Criar arquivos CSV e escrever cabeçalhos
    std::ofstream gado_file("gado.csv");
    std::ofstream mosca_file("mosca.csv");
    std::ofstream besouro_file("besouro.csv");

    std::ofstream gado_file_inicial("gado_inicial.csv");
    std::ofstream mosca_file_inicial("mosca_inicial.csv");
    std::ofstream besouro_file_inicial("besouro_inicial.csv");
    
    // Verifica se os arquivos foram abertos
    if (!(gado_file.is_open() && mosca_file.is_open() && besouro_file.is_open() && gado_file_inicial.is_open() && mosca_file_inicial.is_open() && besouro_file_inicial.is_open())){ 
        std::cerr << "Erro na criação dos arquivos CSV!" << std::endl;
        return 1;
    }
    
    gado_file.close();
    mosca_file.close();
    besouro_file.close();

    
    // Medição de tempo
    auto inicio = std::chrono::high_resolution_clock::now();
    model.inicializarModelo();
    auto fim = std::chrono::high_resolution_clock::now();
    auto duracao = std::chrono::duration_cast<std::chrono::duration<double>>(fim - inicio);
    // Medição de tempo
    write_csv("gado_inicial.csv", model.getR0(), Nx, Ny, model.getH());
    write_csv("mosca_inicial.csv", model.getM0(), Nx, Ny, model.getH());
    write_csv("besouro_inicial.csv", model.getB0(), Nx, Ny, model.getH());

    tempoAcumulado += duracao.count();


    // Loop temporal principal
    for (int step = 0; step <= Nt; step++) {
        double time = step * dt;
        

        // Medição de tempo começa a partir daqui
        auto inicio = std::chrono::high_resolution_clock::now();
        model.atualizarModelo();
        auto fim = std::chrono::high_resolution_clock::now();
        auto duracao = std::chrono::duration_cast<std::chrono::duration<double>>(fim - inicio);
        tempoAcumulado += duracao.count();
        // Medição de tempo termina aqui

    }
    // Salvar resultados em CSV 
    write_csv("gado.csv", model.getR0(), Nx, Ny, model.getH());
    write_csv("mosca.csv", model.getM0(), Nx, Ny, model.getH());
    write_csv("besouro.csv", model.getB0(), Nx, Ny, model.getH());


    std::cout << "Tempo total de execução: " << tempoAcumulado << " segundos" << std::endl;    
    return 0;
}