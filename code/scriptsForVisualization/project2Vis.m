data = readmatrix("../../results/COIMatrix.txt"); %referenced import text files matlab documentation

% now I am going to "clean" the data so that I can utilize spy to plot how
% things are changing

data_clean = data;

for i = 2:1:15
    for j = 1:1:8
        if (data_clean(i,j) == data(i-1, j))
            data_clean(i,j) = 0; %if the data hasn't changed since the last iteration, make it zero. 
        end 
    end 
end 

spy_mat = ones(1,8); % use this for plotting the entries as cyan each step
base = zeros(1,8); %used for making base legend


%setting up videowriter
v = VideoWriter("../../writeup/images/gaussSeidelVis.avi"); %referenced from MATLABS videowriter documentation
v.FrameRate = 1;
open(v)


iter = 1;
%defining figure, size, and location
f = figure;
f.Position = [500,250,1000, 300];

for i = 1:1:15 %for each row
    %the following is just a lot of formatting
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
    ax.YTick = [1];
    ax.XTick = [1,2,3,4,5,6,7,8];
    ax.XTickLabel = [0,1,2,3,4,5,6,7];
    ax.TitleHorizontalAlignment = 'left';
    lgd = legend({'globalData', 'Black Alg. Updated globalData Entries','Red Alg. Updated globalData Entries'}, 'FontSize', 12, 'Position',[0.640327902838536 0.732459680548599 0.298749991424382 0.226666660408179] , "AutoUpdate","off"); %from reference of matlab legend properties documentation, position and size made by moving legend to where I wanted it after plot and then asking matlab to show me the code for the legend so i can plot it exactly there

    [t,s] = title('globalData Entries Updated By the Gauss Seidel Algorithm', ['Iteration Number: ', num2str(iter)]); %referenced MATLABs title documentation
    xlabel("globalData Entry Index")

    %here's the good stuff
    if  i == 3 || i == 6 || i == 9 || i == 12 || i == 15 %if on a row that black alg. updated
        spy(spy_mat, 'c', 50) %plot base data in cyan
        spy(data_clean(i,:), 'k', 50)    %plot cleaned data in black (only points that have been updated since the last data output)
        for j = 2:2:8
            posx = [(j - 0.1)];
            posy = [0.75];
            txt = num2str(data(i,j)); % referenenced MATLABs text documetation for all of the text outputs
            text(posx, posy,txt, 'Color','k') %formatting text to only be black where we expect updates
        end
        for j = 1:2:8
            posx = [(j - 0.1)];
            posy = [0.75];
            txt = num2str(data(i,j));
            text(posx, posy,txt, 'Color','c')    %formatting text to be cyan where we do not expect updates
        end
        iter = iter + 1;
    elseif i == 2 || i == 5 || i == 8 || i == 11 || i ==14    %if on a row that red alg. updated
        spy(spy_mat, 'c', 50) %plot base data in cyan
        spy(data_clean(i,:), 'r', 50) %plot cleaned data in red (only points that have been updated since the last data output)
        for j = 1:2:8
            posx = [(j - 0.1)];
            posy = [0.75];
            txt = num2str(data(i,j));
            text(posx, posy,txt, 'Color','r') %formatting text to only be red where we expect updates
        end
        for j = 2:2:8
            posx = [(j - 0.1)];
            posy = [0.75];
            txt = num2str(data(i,j));
            text(posx, posy,txt, 'Color','c') %formatting text to be cyan where we do not expect updates
        end
    else 
            spy(spy_mat, 'c', 50) %referenced MATLAB spy documentation, if on a row that we know is the beginning of an iteration, plot everything in cyan
            for j = 1:1:8
                posx = [(j - 0.1)];
                posy = [0.75];
                txt = num2str(data(i,j));
                text(posx, posy,txt, 'Color','c') %formatting text to be cyan everywhere, since we do not expect any changes here.
            end 
    end
  
    pause(1)
    frame1 = getframe(gcf); %add frame to video
    writeVideo(v,frame1); %write frame to video
    clf %clear everything for the next iteration
end
hold off
close(v) %close video

