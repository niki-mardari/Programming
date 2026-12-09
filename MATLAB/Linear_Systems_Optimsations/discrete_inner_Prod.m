% Matlab Script for Discrete Inner product and Cosine
% angle function 

% Inputs: v1 and v2 of any dimension
% Outputs: inner_prod and cos_val

% Function to calculate discrete inner product and cos of angles
function [inner_prod, cos_val] = discrete_inner_Prod(v1,v2)
%Convert to column vectors
v1 = v1(:);
v2 = v2(:);
%compute inner product (How much two vectors point in the same direction)
inner_prod = v1'*v2;
% compute magnitudes (lengths)
magn_v1 = norm(v1);
magn_v2 = norm(v2);
% compute the cos angle in degrees (How much they align with each other)
cos_val = acosd(inner_prod / (magn_v1 * magn_v2));
end