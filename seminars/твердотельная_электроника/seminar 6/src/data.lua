-- Семинар 6, вариант 1. Длины в см, концентрации в см^(-3), время в с.
local d = {
    Ne = 1e20, Nb = 1e18, Nc = 1e15,
    xe = 0.10e-4, xc = 0.22e-4,
    tau_e = 10e-9, tau_b = 100e-9,
    Ne_eff = 4e18, -- только для числа Гуммеля эмиттера
    mu_p = 50,     -- см^2/(В с), по условию
    T = 300, ni = 1.5e10,
    vt = 25.8e-3, q = 1.6e-19,
    eps = 11.9 * 8.86e-14, -- Ф/см
}

-- Задачи 2 и 3. Слева и справа от перехода по оси глубины x.
local function junction(left, right, x)
    local phi = d.vt * math.log(left * right / d.ni^2)
    local width = math.sqrt(2 * d.eps * phi / d.q * (1 / left + 1 / right))
    local l = width * right / (left + right)
    local r = width * left / (left + right)
    return {phi = phi, width = width, l = l, r = r, x1 = x - l, x2 = x + r}
end
d.eb = junction(d.Ne, d.Nb, d.xe)
d.bc = junction(d.Nb, d.Nc, d.xc)

-- Задача 4. Нейтральные ширины и диффузия электронов в базе.
d.We = d.eb.x1
d.Wb = d.bc.x1 - d.eb.x2
assert(d.We > 0 and d.Wb > 0, "ОПЗ перекрывают нейтральную область")
d.mu_n = 1300 * (1 - 0.115 * math.log(d.Nb / 3e15))
d.Dn = d.vt * d.mu_n
d.Ln = math.sqrt(d.Dn * d.tau_b)

-- Задача 5. Числа Гуммеля тонких областей, с/см^4.
d.Dp = d.vt * d.mu_p
d.Lp = math.sqrt(d.Dp * d.tau_e)
d.Ge = d.Ne_eff * d.We / d.Dp
d.Gb = d.Nb * d.Wb / d.Dn

-- Задача 6. Эффективность инжекции и перенос через однородную базу.
d.gamma = d.Ge / (d.Ge + d.Gb)
local z = d.Wb / d.Ln
d.transport = 2 / (math.exp(z) + math.exp(-z))
d.alpha = d.gamma * d.transport
d.beta = d.alpha / (1 - d.alpha)

-- Оценка с разложением по малым Gb/Ge и Wb/Ln.
d.alpha_approx = (1 - d.Gb / d.Ge) * (1 - z^2 / 2)
d.beta_approx = d.alpha_approx / (1 - d.alpha_approx)

return d
