% Matlab Script for Continuous Inner product and Cosine
% angle function using trapezoidal numerical approximation

% A better version would be to use integral functions in Matlab. For the
% assignment goals it was required to use discrete inner product.

% Inputs: t (period), x (function 1) and y (function 2)
% Outputs: inner_prod and cos_val

% Function to calculate continuous inner product and cos of angles
function [inner_prod_xy, cos_xy] = continuous_inner_Prod(t, x, y)
%compute inner product (How much two functions relate) approximation using trapezoidal rule
inner_prod_xy = trapz(t, x .* y);
% compute magnitudes (lengths)
magn_x = sqrt(trapz(t, x.^2));
magn_y = sqrt(trapz(t, y.^2));
% compute the cos angle in degrees (How much they align with each other)
cos_xy = acosd(inner_prod_xy / (magn_x * magn_y));

end