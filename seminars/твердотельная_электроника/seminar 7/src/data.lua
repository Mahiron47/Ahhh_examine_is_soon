-- Семинар 7, вариант 1. Длины в см, энергии в эВ, токи в А.
local d = {
    eps0 = 8.85e-14, eps_si = 12, eps_d = 4,
    q = 1.6e-19, vt = 25.8e-3, ni = 1.5e10,
    chi = 4.15, Eg = 1.12, phi_m = 3,
    Nd = 1e13, Nss = 1e10, thickness = 100e-7,
    mu = 500, W_L = 20 / 5,
    target = -1, ugs = -3,
}

-- Задача 3. n-Si, положительный фиксированный заряд у границы с Si.
d.Cd = d.eps_d * d.eps0 / d.thickness
d.F = d.vt * math.log(d.Nd / d.ni)
d.phi_s = d.chi + d.Eg / 2 - d.F
d.Qss = d.q * d.Nss
d.flat = d.phi_m - d.phi_s - d.Qss / d.Cd
d.depletion = math.sqrt(4 * d.eps_si * d.eps0 * d.F / (d.q * d.Nd))
d.Qb = d.q * d.Nd * d.depletion
d.threshold = d.flat - 2 * d.F - d.Qb / d.Cd

-- Задача 5. Поверхностная доза акцепторов в приближении тонкого слоя.
d.shift = d.target - d.threshold
d.dose = d.Cd * d.shift / d.q
d.depth = 1e-6 -- 10 нм, толщина приповерхностного слоя
d.Na = d.dose / d.depth

-- Задачи 4 и 6. Положительное направление тока задано внутрь стока.
d.K = d.mu * d.Cd * d.W_L
local function drain(ugs, uds, threshold)
    local overdrive = math.max(0, threshold - ugs)
    local u = math.min(-uds, overdrive)
    return -d.K * (overdrive * u - u^2 / 2)
end
d.overdrive = d.target - d.ugs
d.I1 = drain(d.ugs, -1, d.target)
d.I5 = drain(d.ugs, -5, d.target)

-- Координаты в В и мкА для pgfplots. Включаем границы режимов.
function d.curve(transfer)
    local points = {}
    local function point(x, current)
        points[#points + 1] = string.format("(%.8f,%.8f)", x, current * 1e6)
    end
    for i = 0, 100 do
        if transfer then
            local x = -5 + (5 + d.threshold) * i / 100
            point(x, drain(x, -5, d.threshold))
        else
            local x = -5 + i / 20
            point(x, drain(d.ugs, x, d.target))
        end
    end
    if transfer then point(0, 0) end
    return table.concat(points, " ")
end

return d
