local data = {}

data.T = 300 -- К
data.phi_T = 25.8e-3 -- kT/e, В
data.n_i = 1.5e10 -- см^-3

--- Задание 1
data.N_e = 10^20 -- см^-3 (эмиттер n+)
data.N_b = 10^18 -- см^-3 (база p)

-- Модули (E_F - E_i)/e в нейтральных областях
data.phi_0e = data.phi_T * math.log(data.N_e / data.n_i) -- В
data.phi_0b = data.phi_T * math.log(data.N_b / data.n_i) -- В
data.phi_k = data.phi_0e + data.phi_0b -- Полная контактная разность потенциалов, В

-- Падения контактного потенциала на ОПЗ эмиттера и базы
data.delta_phi_0e = data.phi_k * (data.N_b / (data.N_e + data.N_b)) -- В
data.delta_phi_0b = data.phi_k * (data.N_e / (data.N_e + data.N_b)) -- В

--- Задание 2
data.trans_type = "n^+-p"

--- Задание 3
data.n_p0 = data.n_i^2 / data.N_b -- см^-3
-- При δ = 1 на краю базы n ≈ N_б, p ≈ 2 N_б.
data.U_delta_1 = data.phi_T * math.log(2 * data.N_b^2 / data.n_i^2) -- В

--- Задание 4
data.region_type = "n"
data.w_um = 1 -- мкм
data.w = data.w_um * 10^-4 -- см
data.N_d = 10^18 -- см^-3
data.tau_ns = 10 -- нс
data.tau = data.tau_ns * 10^-9 -- с
data.p_n0 = (data.n_i^2) / data.N_d -- см^-3
-- Дырки в Si при 10^16 < N_d < 10^19 см^(-3).
data.mu_p = 480 * (1 - 0.130 * math.log(data.N_d / 1e16)) -- см^2/(В·с)
data.D_p = data.phi_T * data.mu_p -- см^2/с
data.L_p = math.sqrt(data.D_p * data.tau) -- см
data.L_p_um = data.L_p * 10^4 -- мкм

local minority_dist = require("handle").minority_dist
data.fwd = minority_dist:new(data.p_n0, 5, data.w_um, data.L_p_um)
data.rev = minority_dist:new(data.p_n0, -5, data.w_um, data.L_p_um)
data.x_um = {}
for i = 0, 20 do
    data.x_um[i + 1] = data.w_um * i / 20
end

return data
