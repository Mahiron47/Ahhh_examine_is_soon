local handle = {}

local minority_dist = {}
minority_dist.__index = minority_dist

function minority_dist:new(pn0, U_ratio, w, Lp)
    local instance = setmetatable({}, self)
    instance.pn0 = pn0
    instance.U_ratio = U_ratio
    instance.w = w
    instance.Lp = Lp
    return instance
end

local function sinh(t)
    return (math.exp(t) - math.exp(-t)) / 2
end

function minority_dist:evaluate(x)
    assert(x >= 0 and x <= self.w, "Координата вне нейтральной области")
    local delta_p0 = self.pn0 * (math.exp(self.U_ratio) - 1)
    -- На омическом контакте (x = w) избыток дырок равен нулю.
    local delta_p = delta_p0 * sinh((self.w - x) / self.Lp) / sinh(self.w / self.Lp)
    return self.pn0 + delta_p
end

function minority_dist:get_values(x_list)
    local values = {}
    for _, x in ipairs(x_list) do
        table.insert(values, self:evaluate(x))
    end
    return values
end

handle.minority_dist = minority_dist

return handle
