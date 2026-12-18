-- Семинар 5, вариант 1. Длины в см, токи в А, время в с.
local d = {
    w = 1e-4,          -- 1 мкм
    tau = 10e-9,       -- 10 нс
    N = 1e18,          -- акцепторы, см^(-3)
    S = 100 * 1e-8,    -- 100 мкм^2
    I = 1e-3,          -- 1 мА
    T = 300,
    ni = 1.5e10,      -- Si, см^(-3)
    q = 1.6e-19,
    phi_T = 25.8e-3,    -- kT/q, В
}

-- 1. При N = 10^18 см^(-3) обе подвижности зависят от ln(N/N1).
d.mu_n = 1300 * (1 - 0.115 * math.log(d.N / 3e15))
d.mu_p = 480 * (1 - 0.130 * math.log(d.N / 1e16))
d.D = d.phi_T * d.mu_n
d.L = math.sqrt(d.D * d.tau)
d.ratio = d.w / d.L
d.G = d.N * d.w / d.D

-- 2. Тепловой ток в приближении тонкой базы.
d.js = d.q * d.ni^2 / d.G
d.Is = d.js * d.S
-- Проверка с учётом рекомбинации и идеального омического контакта.
local a = math.exp(-2 * d.ratio)
d.w_eff = d.L * (1 - a) / (1 + a) -- L tanh(w/L)
d.js_eff = d.js * d.w / d.w_eff
d.Is_eff = d.js_eff * d.S

-- 3. Сопротивление однородной базы.
d.sigma = d.q * d.N * d.mu_p
d.rho = 1 / d.sigma
d.R = d.rho * d.w / d.S

-- 4. Прямое смещение.
d.Ub = d.I * d.R
d.Upn = d.phi_T * math.log(1 + d.I / d.Is)
d.U = d.Upn + d.Ub
d.Upn_eff = d.phi_T * math.log(1 + d.I / d.Is_eff)
d.U_eff = d.Upn_eff + d.Ub

-- 5. Равенство дифференциального сопротивления перехода и сопротивления базы.
d.I_B = d.phi_T / d.R - d.Is
d.r_pn = d.phi_T / (d.I + d.Is)

return d
