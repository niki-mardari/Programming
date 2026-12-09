% Matlab Script for projection of vector function

% Function to calculate discrete inner product and projection vector
% Inputs: v1 and v2 of any dimension
% Outputs: Orthogonal Projection 

function [inner_prod, projection_val] = projection_x_onto_y(v1,v2)
%Convert to column vectors
v1 = v1(:);
v2 = v2(:);
%compute inner product (How much two vectors point in the same direction)
inner_prod = v1'*v2;
% compute magnitudes (length) for projection 
magn_v2 = norm(v2)^2;
% compute the projection val 
projection_val = (inner_prod / (magn_v2)) * v2;
end