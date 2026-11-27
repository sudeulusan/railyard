#include "Planner.h"

/* Level 6. The three planners of Planner.h:
 *   planRookie  GIVEN, an example of a planner. Read it before you start.
 *   planGreedy  YOU, the greedy yard master of Section 6.2.
 *   planTrain   YOU, your own planner (Section 6.3).
 * You may add helper functions to this file (make them static).
 */

// Makes a move on the working copy of the yard and writes it into the plan.
static void go(Yard &yard, MoveList &plan, int from, int to)
{
    yard.move(from, to);
    plan.add(from, to);
}

// ---------------------------------------------------------------- Rookie (GIVEN)

// The first siding with room that is not 'except' (0 if there is none).
static int sidingWithRoom(const Yard &yard, int except)
{
    for (int s = 1; s <= yard.getNumSidings(); ++s)
        if (s != except && yard.getSiding(s).size() < yard.getSidingCapacity())
            return s;
    return 0;
}
static int greedyMove(const Yard &yard, int except, int w,bool skipEmpty) {
  int bestGoodSiding = 0;
  int bestGoodVal = 0;
  int bestBadSiding = 0;
  int bestBadVal = 0;
  int out = 0;

  for (int s = 1; s <= yard.getNumSidings(); ++s) {
    if (s != except && yard.getSiding(s).size() < yard.getSidingCapacity()) {
      if (!(yard.getSiding(s).peek(out))) {
        if (skipEmpty) {
          continue;
        } else {
          out = yard.getTrainSize() + 1;
        }
      }
      if (out > w) {
        if (out < bestGoodVal || bestGoodVal == 0) {
          bestGoodSiding = s;
          bestGoodVal = out;
        }
      } else {
        if (out > bestBadVal) {
          bestBadSiding = s;
          bestBadVal = out;
        }
      }
    }
  }
  if(skipEmpty && bestGoodSiding == 0 && bestBadSiding == 0){
     return greedyMove(yard,except,w,false);
  }
  if (bestGoodVal != 0){
    return bestGoodSiding;
  }
  else{
    return bestBadSiding;
  }
}
//  1. Park the whole train: every wagon goes from A to the first siding that has room.
//  2. Dig the wagons out in order: move the wagons above the next wagon to other
//     sidings, then send the next wagon to D.
// Step 2 cannot get stuck in a League yard (Section 6.1 explains why).
void planRookie(const Yard &start, MoveList &plan)
{
    Yard yard = start; // work on a copy

    while (!yard.getArrival().isEmpty())
        go(yard, plan, TRACK_A, sidingWithRoom(yard, 0));

    while (!yard.isAssembled())
    {
        int next = yard.nextWagon();
        int home = 0; // the siding that holds the next wagon
        for (int s = 1; s <= yard.getNumSidings() && home == 0; ++s)
            if (yard.getSiding(s).indexOf(next) != -1)
                home = s;

        int above = yard.getSiding(home).size() - 1 - yard.getSiding(home).indexOf(next);
        for (int i = 0; i < above; ++i)
            go(yard, plan, home, sidingWithRoom(yard, home));
        go(yard, plan, home, TRACK_D);
    }
}

// ---------------------------------------------------------------- Greedy (YOU)

void planGreedy(const Yard &start, MoveList &plan)
{   
    
    Yard yard = start; // work on a copy
    while (!yard.isAssembled())
    {   
        int out = 0;
        int next = yard.nextWagon();
        int home = 0; // the siding that holds the next wagon
        for (int s = 1; s <= yard.getNumSidings() && home == 0; ++s)
            if (yard.getSiding(s).indexOf(next) != -1)
                home = s;

        bool wagoonGone =false;
        if(home == 0){
            yard.getArrival().peek(out);
            if (out == next){
                go(yard, plan, TRACK_A, TRACK_D);
                wagoonGone =true;
                
            }
        }
        else{
            yard.getSiding(home).peek(out);
            if(out == next){
                go(yard, plan, home, TRACK_D);
                wagoonGone=true;
            }
        }
        if(!wagoonGone){
            int best =greedyMove(yard,home,out,false);
            if(home == 0){
                go(yard, plan, TRACK_A, best);
            }
            else{
                go(yard, plan, home, best);
            }
            
        }
        
        
    }
    // TODO: Section 6.2. Work on a copy of 'start'. Until the train is assembled:
    //    1. If the next wagon is at the front of A or on top of a siding, send it to D.
    //    2. Otherwise move the wagon in front of it (the front wagon of A, or the top
    //       wagon of its siding) to the siding that the greedy rule chooses.
    //  Follow the rule exactly: every move of your plan is compared with the move of the rule.
    
}

// ---------------------------------------------------------------- your planner (YOU)

static int greedyMoveCount(Yard &yard) {
  int limit = yard.getTrainSize() * 50;
  while (!yard.isAssembled()) {
    if (yard.getMoves() > limit) {
      return 1000000;
    }
    
    int out = 0;
    int next = yard.nextWagon();
    int home = TRACK_A; // the siding that holds the next wagon
    if (yard.getLoop().indexOf(next) != -1) {
      home = TRACK_L;
    }

    for (int s = 1; s <= yard.getNumSidings() && home == 0; ++s)
      if (yard.getSiding(s).indexOf(next) != -1) {
        home = s;
        break;
      }
    if (!yard.movable(home, out)) {
      return 1000000;
    }
    if (out == next) {
      if (yard.move(home, TRACK_D) != MOVE_OK) {
        return 1000000;
      } 
      }
      else {
        int best = greedyMove(yard, home, out, false);
        if (best == 0) {
          return 1000000;
        }
        if (yard.move(home, best) != MOVE_OK) {
          return 1000000;
        }
      }
    
    
  }
  return yard.getMoves();
}

    

static int planMove(const Yard &yard, int home, int w) {
  double scaleConst = 0.3;
  int biggerCount = 0;
  int start = (home == TRACK_A) ? 1 : 0;
  int m = yard.getArrival().size() - start;

  int scale = m * scaleConst;
  if(m>0 && scale ==0){
    scale=1;
  }
  for (int k = start; k < start + scale; k++) {
    if (yard.getArrival().get(k) > w) {
      biggerCount++;
    }
  }
  return greedyMove(yard, home, w, biggerCount * 2 > scale);
}
static int moveDecide(const Yard &yard,int home){
    int count=0;
    int bestCount=0;
    int sidingNum=0;
    int next = yard.nextWagon();
    int nextPosition=0;
    int out=0;

    
    if(yard.getLoopCapacity()> 0 && yard.getLoop().size() < yard.getLoopCapacity()){
      
        Yard copy = yard;
        copy.move(home,TRACK_L);
        int next = yard.nextWagon();
        
        if (0 == yard.getLoop().indexOf(next)){
          copy.move(TRACK_L,TRACK_D);
        }
        
      
    }
    for (int s = 1; s <= yard.getNumSidings(); ++s) {
    if (s != home && yard.getSiding(s).size() < yard.getSidingCapacity()) {
            Yard copy = yard;
            copy.move(home,s);
            count =greedyMoveCount(copy);
            if(sidingNum == 0 || bestCount > count){
                bestCount = count;
                sidingNum = s;
            }
        } 
    }
    return sidingNum; 
}

void planTrain(const Yard &start, MoveList &plan)
{   
    Yard yardGreedy = start; //copy 1
    Yard yard = start; //copy 2
    
    while (!yard.isAssembled())
    {   
        int out = 0;
        int best=0;
        int next = yard.nextWagon();
        int home = 0; // the siding that holds the next wagon
        for (int s = 1; s <= yard.getNumSidings() && home == 0; ++s)
            if (yard.getSiding(s).indexOf(next) != -1)
                home = s;

        bool wagoonGone =false;
        if(home == 0){
            yard.getArrival().peek(out);
            if (out == next){
                go(yard, plan, TRACK_A, TRACK_D);
                wagoonGone =true;
                
            }
        }
        else{
            yard.getSiding(home).peek(out);
            if(out == next){
                go(yard, plan, home, TRACK_D);
                wagoonGone=true;
            }
        }
        if(!wagoonGone){
          if(start.getTrainSize()<300){
            best =moveDecide(yard, home);
          }
          else{
            best =planMove(yard, home, out);
          }
             
            if(home == 0){
                go(yard, plan, TRACK_A, best);
            }
            else{
                go(yard, plan, home, best);
            }
            
        }
        
        
    }
    if(greedyMoveCount(yardGreedy)<plan.size()){
      plan.clear();
      planGreedy(start, plan);
    }



    // TODO: Section 6.3: your own planner. Any legal plan counts and shorter is better.
    //  You may start from the greedy plan and improve it, or write something new.
     // the greedy plan until you have something better
}
