# Articulus C++ Assignment

This project contains my implementation of the two C++/OpenGL problems from
the assignment. Both problems run in the same window and use the supplied
GLUT project skeleton.

The project is built for Visual Studio 2013 using the `v120` platform toolset
and the Win32 configuration.

## Running the project

1. Open `Assignment.sln` in Visual Studio.
2. Build the `Assignment` project.
3. Run the application.

The required GLUT files are included in the project folder.

The `screenshots` folder contains examples of the initial grid, rasterized
circle, selected points, and fitted circle.

## Using the application

Press `1` for circle rasterization.

- Hold the left mouse button at the circle center.
- Drag to set the radius.
- Release the mouse button to rasterize the circle.
- A new drag clears the previous result.

Press `2` for best-fit circle.

- Click a grid point to select or deselect it.
- Press `G` to calculate the circle.
- Press `C` to clear the selected points.

Press `Esc` to close the application.

## Implementation notes

The grid is stored separately from the canvas coordinates. This allows the
circle center to remain at the exact mouse position instead of being snapped
to a grid point.

For rasterization, every grid point is checked against the requested radius.
Points within half a grid spacing are highlighted. The nearest point is used
when no point falls inside that range. The smallest and largest selected
radial distances are used for the inner and outer circles.

For the best-fit circle, the selected points are translated by their mean
coordinates. A least-squares system is solved for the circle equation, and the
resulting coefficients are converted to a center and radius. The program
rejects selections with fewer than three points or a singular system.

## Test notes

- **0 points:** press `G` in best-fit mode with no selected points; the
  application reports that at least three points are required.
- **1 point:** select one grid point and press `G`; the application reports
  that at least three points are required.
- **2 points:** select two grid points and press `G`; the application reports
  that at least three points are required.
- **3 collinear points:** select three points on a straight line and press
  `G`; the application rejects the singular system.
- **Zero-radius click:** press and release the left mouse button at the same
  point; the nearest grid point is selected without a crash.
- **Second drag:** complete one rasterization, drag again, and release; the
  previous highlighted points and circles are cleared before the new result
  is displayed.
- **Corner checks:** click the top-left, top-right, bottom-left, and
  bottom-right grid points in best-fit mode; the point at the clicked corner
  turns blue.

## Known limitations

- The starter `drawCircle` helper accepts integer center and radius values,
  so the displayed circle can be off by up to one pixel.
- Invalid best-fit input is reported in the console.

## Demo

The recording is in demo/demo.mp4.
Video link (if too large for the repo): <add link here>
