data = readmatrix("COIMatrix.txt"); %referenced import text files matlab documentation

% now I am going to "clean" the data so that I can utilize spy to plot how
% things are changing

data_clean = data;

for i = 2:1:10
    for j = 1:1:8
        if (data_clean(i,j) == data(i-1, j))
            data_clean(i,j) = 0;
        end 
    end 
end 

spy_mat = ones(1,8);
base = zeros(1,8);



v = VideoWriter("gaussSeidelVis.avi"); %referenced from MATLABS videowriter documentation
v.FrameRate = 1;
open(v)


iter = 1;

f = figure;
f.Position = [500,250,1000, 300];
hold on
spy(base, 'c',30);
spy(base, 'k', 30);
spy(base, 'r', 30); %last three lines referenced from matlab community post
xlabel("Vector Entries")

%all gca (ex, ax.FontSize) information below is referenced from MATLABs gca
%documentation and MATLABs axes documentation
ax = gca; 
ax.FontSize = 12;
ax.YTickLabel = [];
ax.YTick = [];
ax.XTick = [1,2,3,4,5,6,7,8];
ax.XTickLabel = [0,1,2,3,4,5,6,7];
ax.TitleHorizontalAlignment = 'left';
lgd = legend({'globalData', 'Black Alg. Updated globalData Entries','Red Alg. Updated globalData Entries'}, 'FontSize', 12, 'Position',[0.640327902838536 0.732459680548599 0.298749991424382 0.226666660408179] , "AutoUpdate","off"); %from reference of matlab legend properties documentation, position and size made by moving legend to where I wanted it after plot and then asking matlab to show me the code for the legend so i can plot it exactly there

for i = 1:1:10
    [t,s] = title('globalData Entries Updated By the Gauss Seidel Algorithm', ['Iteration Number: ', num2str(iter)]); %referenced MATLABs title documentation
    spy(spy_mat, 'c', 50) %referenced MATLAB spy documentation
    xlabel("globalData Entry Index")
    frame = getframe(gcf);
    writeVideo(v,frame);
    pause(1)
    if(mod(i,2) == 0)
        spy(data_clean(i,:), 'k', 50)
        iter = iter + 1;
    else
        spy(data_clean(i,:), 'r', 50)
    end
    xlabel("globalData Entry Index")
    frame1 = getframe(gcf);
    writeVideo(v,frame1);
end
hold off
close(v)

